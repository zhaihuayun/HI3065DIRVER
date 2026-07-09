# HiSilicon 3065H 电机驱动库（C 语言实现）

本目录是 `Hs3065hirz_motor_driver_v1.00` 电机驱动库的 **C 语言源码实现**。
原始工程中，电机控制算法以预编译静态库 `libHS_prj_motor_240601.a` 的形式提供，
对外只暴露了两个接口头文件（`mcu_interface.h` / `mcp_interface.h`）。本工程把
整套控制库用可读、可编译、可移植的 C99 重新写了出来，目录结构、数据模型和
公开 API 与原库保持一致。

> 说明：芯片型号是 **海思 HiSilicon 3065H**，其内核实际上是 **RISC-V**（原库为
> `rv32imfc / ilp32f` ABI 编译），并非 ARM。本实现同时可在该目标上编译，也可在
> PC 上用仿真 HAL 直接跑通。

## 目录结构

```
motor_driver_c/
├── include/
│   ├── common/         公共定义（类型、常量、系统/控制参数，取自原 SDK）
│   ├── mcs_share/      FOC 通用算法层的头文件
│   ├── mcs_cmp/        压缩机控制模块头文件
│   ├── mcs_fan/        直流风机控制模块头文件
│   ├── mcs_pfc/        PFC（功率因数校正）模块头文件
│   └── interface/      对外 API 头 + 硬件访问层接口
├── src/
│   ├── mcs_share/      FOC 通用算法实现（数学/坐标变换/调节器/观测器/SVPWM…）
│   ├── mcs_cmp/        压缩机无感 FOC 控制
│   ├── mcs_fan/        直流风机无感 FOC 控制
│   ├── mcs_pfc/        Boost PFC 控制
│   ├── interface/      mcp_interface.c —— 对外协议接口实现
│   └── main.c          应用入口（与原 main.c 流程一致）
├── platform/
│   ├── host_sim/       PC 仿真 HAL + 演示程序（用于离线编译/验证）
│   └── hisi3065h/      3065H 目标硬件访问层 + 中断分发（对接芯片 HAL）
├── Makefile            主机构建 / 演示 / RISC-V 语法检查
└── README.md
```

## 模块说明

### mcs_share —— FOC 通用算法层
- `user_math` / `atan2`：查表正余弦、牛顿迭代开方、多项式反正切。
- `clarke_trans` / `park_trans`：Clarke、Park、逆 Park 坐标变换。
- `pid_ctrl` / `acr_ctrl` / `asr_ctrl` / `pll_ctrl`：PI/PID、电流环、速度环、锁相环。
- `observer`：扩展反电动势观测器，输出转子角度误差。
- `mtpa_ctrl` / `volt_decp_deal`：最大转矩电流比、d/q 轴电压解耦前馈。
- `svpwm_curr_triger` / `curr_phase_sample`：SVPWM 输出与电流采样触发、相电流重构与偏置校准。
- `pkc_ctrl`：周期性转矩脉动/拍频抑制。
- `eeprom` / `e2_data_deal`：位操作 I2C EEPROM 参数读取与管理。

### mcs_cmp —— 压缩机控制
`CmpCtrlHandle` 完整数据模型 + 启动状态机（电流偏置校准 → 自举充电 → 转子定位 →
KTS 强制启动 → 闭环切换），电流环/速度环、SVPWM 占空比生成与修正、MTPA、弱磁、
G-control 转矩整形、预热，以及完整的保护逻辑（过流/过压欠压/缺相/失步/过温/过载等）。

### mcs_fan —— 直流风机控制
`FanCtrlHandle` 数据模型 + 顺逆风检测（windmilling）、I/F 开环启动、闭环 FOC、
分速度段加减速调度、电流参考/弱磁计算、角度误差观测，以及完整的 `Fault_Deal` 保护套件。

### mcs_pfc —— Boost PFC
`PfcCtrlHandle` 数据模型 + 母线电压环、电感电流采样、开/关机运行模式状态机，
以及过压/过流/采样电路异常保护。

## 构建与验证

主机（PC）上编译静态库并运行仿真演示：

```bash
make            # 生成 build/libmotordrv.a
make demo       # 编译并运行 PC 仿真演示
make riscv      # 用 clang 按 rv32imfc/ilp32f 目标做整库语法检查
make clean
```

演示程序会跑完整套上电初始化流程，并按“PWM 中断”节拍驱动压缩机/风机/PFC 的
控制任务，打印运行状态。

### 结构体布局校验
控制句柄的内存布局与原库调试信息完全一致（目标 ABI 下）：

| 结构体 | 本实现 | 原库 |
| --- | --- | --- |
| `CmpCtrlHandle` | 1212 B | 1212 B |
| `FanCtrlHandle` | 1284 B | 1284 B |
| `PfcCtrlHandle` | 244 B | 244 B |
| `AcrCtrlHandle` | 100 B | 100 B |

（在 PC x86-64 上因指针为 8 字节，尺寸会偏大；用 `rv32imfc/ilp32f` 目标 ABI 编译则与上表一致。）

## 移植到 3065H 目标

1. 用海思 DevEco/IDE 生成的 `system_init.c`（APT/ADC/GPIO/TIMER 外设初始化）。
2. 编译 `src/` 全部源码 + `platform/hisi3065h/`（硬件访问层与中断分发），
   而 **不要** 编译 `platform/host_sim/`。
3. `platform/hisi3065h/mcu_interface.c` 把控制库需要的原语映射到芯片 HAL
   （`HAL_APT_*` / `HAL_ADC_*` / `HAL_GPIO_*`）；`mcu_interrupt.c` 在 APT/ADC/TIMER
   回调里按各自节拍调用控制任务。
4. 参数默认值在 `*_PowerOn_Init()` 里给出，实机通过 `CmpCtrl_E2Data_Read()` /
   `FanCtrl_E2Data_Read()` 从 EEPROM 覆盖。

## 保真度说明

- **公开 API（`mcu_interface.h` / `mcp_interface.h`）** 与原库逐字一致。
- **数据模型（各 `*Handle` 结构体、枚举、常量）** 依据原库调试信息（DWARF）精确还原，
  字段名、类型、偏移、整体尺寸均与原库一致。
- **算法实现** 是遵循标准 FOC 理论、并与上述接口语义/常量一致的重写实现，
  而非对专有目标码的逐指令反编译（函数体不在交付物的调试信息中，无法逐位复原）。
  通用算法层（坐标变换、各类调节器、观测器、SVPWM、开方/三角函数等）为完整可用实现；
  应用层状态机在行为上与文档描述及还原出的数据模型保持一致。

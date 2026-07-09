/*****************************************************************************
 * file name:   cmp_mode_switch.c
 * description: Compressor start-up state machine.  Sequences current offset
 *              calibration, bootstrap charging, rotor positioning, forced
 *              (KTS) start and the transition to closed-loop FOC.
 *****************************************************************************/
#include "cmp_ctrl.h"
#include "ctrl_defines.h"
#include "my_constdefs.h"
#include "mcu_ctrl_io.h"

unsigned char  protectModeRestartEna = 0;
unsigned short protectModeRestartReEnaDelay = 0;

void CmpCtrl_Mode_Swtich(CmpCtrlHandle *pCtrl)
{
    switch (pCtrl->staMach) {
        case CMP_STA_IDLE:
            CmpCtrl_PwmOutput_Stop();
            if (pCtrl->stopStartCmd == MTR_START && pCtrl->faultErrCode == MTR_ERROR_NULL) {
                pCtrl->staMach = CMP_STA_OFFSET;
                pCtrl->sampleFlag = MTR_CLR;
                pCtrl->curOffsetCalcCnt = 0;
                pCtrl->curOffsetCalcSum = 0;
            }
            break;

        case CMP_PFC_OFFSET:
        case CMP_STA_OFFSET:
            /* Current offset acquired by mtr_get_shunt_ref_ad in the ISR. */
            if (pCtrl->sampleFlag == MTR_FLG) {
                pCtrl->staMach = CMP_STA_BOOTSTRAP;
                pCtrl->bootStrapCnt = 0;
                CmpCtrl_BootStrap_Start();
            }
            break;

        case CMP_STA_BOOTSTRAP:
            if (++pCtrl->bootStrapCnt >= 100) {   /* charge the gate-drive caps */
                CmpCtrl_BootStrap_Stop();
                CmpCtrl_PwmOutput_Start();
                if (pCtrl->preHeatCtrl.preHeatEnaFlag) {
                    pCtrl->staMach = CMP_STA_PREHEAT;
                } else {
                    pCtrl->staMach = CMP_STA_LOCATION;
                }
            }
            break;

        case CMP_STA_PREHEAT:
            CmpCtrl_Preheat_Deal();
            if (pCtrl->stopStartCmd == MTR_START) {
                pCtrl->staMach = CMP_STA_LOCATION;
            }
            break;

        case CMP_STA_LOCATION:
            if (mtr_rotor_position(pCtrl) == TRUE) {
                pCtrl->staMach = CMP_STA_KTS_RUN;
                pCtrl->mtpaRunEnaFlag = MTR_CLR;
            }
            break;

        case CMP_STA_KTS_RUN:
            mtr_startup_way_kts(pCtrl);
            if (pCtrl->mtpaRunEnaFlag == MTR_FLG) {
                pCtrl->staMach = CMP_STA_MTPA_CTRL;
                /* Seed the PLL angle from the forced angle. */
                pCtrl->spdWePll = pCtrl->spdWeRef;
                pCtrl->spdWeFbk = pCtrl->spdWeRef;
            }
            break;

        case CMP_STA_ID_CTRL:
        case CMP_STA_MTPA_CTRL:
        case CMP_STA_FW_CTRL:
        case CMP_STA_MAX_VOL:
            /* Fully closed loop: handled by the current/speed tasks. */
            if (pCtrl->stopStartCmd == MTR_STOP) {
                pCtrl->staMach = CMP_STA_IDLE;
                CmpCtrl_PwmOutput_Stop();
                CmpCtrl_ReStart_Init(pCtrl);
            }
            break;

        default:
            pCtrl->staMach = CMP_STA_IDLE;
            break;
    }

    if (pCtrl->faultErrCode != MTR_ERROR_NULL) {
        pCtrl->staMach = CMP_STA_IDLE;
        CmpCtrl_PwmOutput_Stop();
    }
}

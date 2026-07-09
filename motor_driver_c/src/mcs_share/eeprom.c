/*****************************************************************************
 * file name:   eeprom.c
 * description: Bit-banged I2C master for a standard 24Cxx EEPROM.
 *****************************************************************************/
#include "eeprom.h"
#include "mtr_hw_io.h"
#include "my_constdefs.h"

#define EE_DEV_ADDR   (0xA0)   /* 24Cxx write control byte */
#define IIC_HALF_US   (2U)

static void iic_delay(void)
{
    MtrCtrl_DelayUs(IIC_HALF_US);
}

void iic_init(void)
{
    MtrCtrl_IIC_SDA_Mode_Set(1);
    MtrCtrl_IIC_SCL_Set(HIGH);
    MtrCtrl_IIC_SDA_Set(HIGH);
}

void iic_start(void)
{
    MtrCtrl_IIC_SDA_Mode_Set(1);
    MtrCtrl_IIC_SDA_Set(HIGH);
    MtrCtrl_IIC_SCL_Set(HIGH);
    iic_delay();
    MtrCtrl_IIC_SDA_Set(LOW);   /* SDA falls while SCL high => start */
    iic_delay();
    MtrCtrl_IIC_SCL_Set(LOW);
}

void iic_stop(void)
{
    MtrCtrl_IIC_SDA_Mode_Set(1);
    MtrCtrl_IIC_SCL_Set(LOW);
    MtrCtrl_IIC_SDA_Set(LOW);
    iic_delay();
    MtrCtrl_IIC_SCL_Set(HIGH);
    iic_delay();
    MtrCtrl_IIC_SDA_Set(HIGH);  /* SDA rises while SCL high => stop */
    iic_delay();
}

void iic_ack(void)
{
    MtrCtrl_IIC_SCL_Set(LOW);
    MtrCtrl_IIC_SDA_Mode_Set(1);
    MtrCtrl_IIC_SDA_Set(LOW);
    iic_delay();
    MtrCtrl_IIC_SCL_Set(HIGH);
    iic_delay();
    MtrCtrl_IIC_SCL_Set(LOW);
}

void iic_noack(void)
{
    MtrCtrl_IIC_SCL_Set(LOW);
    MtrCtrl_IIC_SDA_Mode_Set(1);
    MtrCtrl_IIC_SDA_Set(HIGH);
    iic_delay();
    MtrCtrl_IIC_SCL_Set(HIGH);
    iic_delay();
    MtrCtrl_IIC_SCL_Set(LOW);
}

bool_t iic_response(void)
{
    unsigned char cnt = 0;

    MtrCtrl_IIC_SDA_Mode_Set(0);
    MtrCtrl_IIC_SDA_Set(HIGH);
    iic_delay();
    MtrCtrl_IIC_SCL_Set(HIGH);
    iic_delay();
    while (MtrCtrl_IIC_SDA_Get() != 0) {
        if (++cnt > 250) {
            iic_stop();
            return FALSE;
        }
    }
    MtrCtrl_IIC_SCL_Set(LOW);
    return TRUE;
}

void iic_write_byte(unsigned char dat)
{
    unsigned char i;

    MtrCtrl_IIC_SDA_Mode_Set(1);
    MtrCtrl_IIC_SCL_Set(LOW);
    for (i = 0; i < 8; i++) {
        MtrCtrl_IIC_SDA_Set((dat & 0x80U) ? HIGH : LOW);
        dat <<= 1;
        iic_delay();
        MtrCtrl_IIC_SCL_Set(HIGH);
        iic_delay();
        MtrCtrl_IIC_SCL_Set(LOW);
        iic_delay();
    }
}

unsigned char iic_read_byte(void)
{
    unsigned char i;
    unsigned char dat = 0;

    MtrCtrl_IIC_SDA_Mode_Set(0);
    for (i = 0; i < 8; i++) {
        MtrCtrl_IIC_SCL_Set(LOW);
        iic_delay();
        MtrCtrl_IIC_SCL_Set(HIGH);
        dat <<= 1;
        if (MtrCtrl_IIC_SDA_Get() != 0) {
            dat |= 0x01U;
        }
        iic_delay();
    }
    MtrCtrl_IIC_SCL_Set(LOW);
    return dat;
}

bool_t H_EepSequRD(unsigned short addr, unsigned char *buf, unsigned short len)
{
    unsigned short i;

    iic_start();
    iic_write_byte(EE_DEV_ADDR);
    if (iic_response() == FALSE) { return FALSE; }
    iic_write_byte((unsigned char)(addr >> 8));
    if (iic_response() == FALSE) { return FALSE; }
    iic_write_byte((unsigned char)(addr & 0xFFU));
    if (iic_response() == FALSE) { return FALSE; }

    iic_start();
    iic_write_byte(EE_DEV_ADDR | 0x01U);
    if (iic_response() == FALSE) { return FALSE; }

    for (i = 0; i < len; i++) {
        buf[i] = iic_read_byte();
        if (i + 1 < len) {
            iic_ack();
        } else {
            iic_noack();
        }
    }
    iic_stop();
    return TRUE;
}

bool_t eeprom_read_cq(unsigned short addr, unsigned short *val)
{
    unsigned char b[2];

    if (H_EepSequRD(addr, b, 2) == FALSE) {
        return FALSE;
    }
    *val = (unsigned short)((b[0] << 8) | b[1]);
    return TRUE;
}

bool_t eeprom_data_check(const unsigned char *buf, unsigned short len)
{
    unsigned short i;
    unsigned char sum = 0;

    if (len == 0) {
        return FALSE;
    }
    for (i = 0; i < (unsigned short)(len - 1); i++) {
        sum = (unsigned char)(sum + buf[i]);
    }
    return (sum == buf[len - 1]) ? TRUE : FALSE;
}

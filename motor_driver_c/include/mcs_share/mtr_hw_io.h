/*****************************************************************************
 * file name:   mtr_hw_io.h
 * description: Low level hardware primitives that the control library needs
 *              from the board/interface layer.  These are implemented in the
 *              interface layer (mcu_interface.c) against the HiSilicon 3065H
 *              peripherals, or by a stub for host side simulation/testing.
 *****************************************************************************/
#ifndef _MTR_HW_IO_H_
#define _MTR_HW_IO_H_

/* Bit-banged I2C pins shared with the EEPROM driver. */
void          MtrCtrl_IIC_SCL_Set(unsigned char setVal);
void          MtrCtrl_IIC_SDA_Set(unsigned char setVal);
unsigned char MtrCtrl_IIC_SDA_Get(void);
void          MtrCtrl_IIC_SDA_Mode_Set(unsigned char setVal); /* 0:in 1:out */

/* Blocking microsecond delay used by the bit-banged I2C timing. */
void MtrCtrl_DelayUs(unsigned int us);

#endif /* _MTR_HW_IO_H_ */

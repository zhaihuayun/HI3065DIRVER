/*****************************************************************************
 * file name:   eeprom.h
 * description: Bit-banged I2C EEPROM access for the parameter storage.
 *****************************************************************************/
#ifndef _EEPROM_H_
#define _EEPROM_H_

#include "my_typedefs.h"

void          iic_init(void);
void          iic_start(void);
void          iic_stop(void);
void          iic_ack(void);
void          iic_noack(void);
bool_t        iic_response(void);
void          iic_write_byte(unsigned char dat);
unsigned char iic_read_byte(void);

/* Sequential read of "len" bytes starting at "addr". */
bool_t H_EepSequRD(unsigned short addr, unsigned char *buf, unsigned short len);
/* Read one 16 bit code word (with checksum) from EEPROM. */
bool_t eeprom_read_cq(unsigned short addr, unsigned short *val);
/* Validate an EEPROM data block against its checksum. */
bool_t eeprom_data_check(const unsigned char *buf, unsigned short len);

#endif /* _EEPROM_H_ */

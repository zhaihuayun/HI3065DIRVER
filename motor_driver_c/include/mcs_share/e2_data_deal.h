/*****************************************************************************
 * file name:   e2_data_deal.h
 * description: EEPROM parameter block management (read / check / dispatch).
 *****************************************************************************/
#ifndef _E2_DATA_DEAL_H_
#define _E2_DATA_DEAL_H_

#include "my_typedefs.h"

typedef struct {
    unsigned short baseAddr;    /* start address of the parameter block */
    unsigned short paramCnt;    /* number of parameter bytes            */
    unsigned char  readState;   /* 0: idle, 1: busy, 2: done            */
    unsigned char  errCode;     /* last error code                      */
} EpromInfo;

extern unsigned int  gv_eprom_div_addr;
extern unsigned int  gv_eprom_read_addr;
extern unsigned char fanEpromDataReady;   /* matches mcp_interface.h */
extern EpromInfo     eprom_info;

void          MtrCtrl_E2OffsetVal_Set(unsigned short offset);
unsigned char R_EEErrCode_Get(void);

#endif /* _E2_DATA_DEAL_H_ */

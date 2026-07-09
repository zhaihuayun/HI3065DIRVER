/*****************************************************************************
 * file name:   e2_data_deal.c
 * description: EEPROM parameter block management.
 *****************************************************************************/
#include "e2_data_deal.h"
#include "eeprom.h"
#include "ctrl_defines.h"
#include "my_constdefs.h"

unsigned int  gv_eprom_div_addr  = 0;
unsigned int  gv_eprom_read_addr = 0;
unsigned char fanEpromDataReady  = MTR_CLR;
EpromInfo     eprom_info;

void MtrCtrl_E2OffsetVal_Set(unsigned short offset)
{
    gv_eprom_div_addr = offset;
    gv_eprom_read_addr = offset;
}

unsigned char R_EEErrCode_Get(void)
{
    return eprom_info.errCode;
}

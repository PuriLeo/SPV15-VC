#ifndef __DEV_CHIP_H__
#define __DEV_CHIP_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CHIP_ID***********************************/
#define DEV_CHIP_ID_MASK                                        (0xffffffffUL<<0)
/****CHIP_ID end****/


/***********************************OTP_DATA0***********************************/
#define DEV_CHIP_OTP_DATA0_MASK                                 (0xffffffffUL<<0)
/****OTP_DATA0 end****/


/***********************************OTP_DATA1***********************************/
#define DEV_CHIP_OTP_DATA1_MASK                                 (0xffffffffUL<<0)
/****OTP_DATA1 end****/


/***********************************OTP_DATA2***********************************/
#define DEV_CHIP_OTP_DATA2_MASK                                 (0xffffffffUL<<0)
/****OTP_DATA2 end****/


/***********************************OTP_DATA3***********************************/
#define DEV_CHIP_OTP_DATA3_MASK                                 (0xffffffffUL<<0)
/****OTP_DATA3 end****/


/***********************************OTP_DATA4***********************************/
#define DEV_CHIP_OTP_DATA4_MASK                                 (0xffffffffUL<<0)
/****OTP_DATA4 end****/


/***********************************OTP_DATA5***********************************/
#define DEV_CHIP_OTP_DATA5_MASK                                 (0xffffffffUL<<0)
/****OTP_DATA5 end****/


/***********************************OTP_DATA6***********************************/
#define DEV_CHIP_OTP_DATA6_MASK                                 (0xffffffffUL<<0)
/****OTP_DATA6 end****/


/***********************************OTP_DATA7***********************************/
#define DEV_CHIP_OTP_DATA7_MASK                                 (0xffffffffUL<<0)
/****OTP_DATA7 end****/


/***********************************DEV_CHIP register***********************************/
typedef struct{
    __I     uint32_t    ID;                                      /* 0x0    Chip ID */
            uint32_t    RESERVED0[3];
    __I     uint32_t    OTP_DATA0;                               /* 0x10    Efuse Data0 */
    __I     uint32_t    OTP_DATA1;                               /* 0x14    Efuse Data1 */
    __I     uint32_t    OTP_DATA2;                               /* 0x18    Efuse Data2 */
    __I     uint32_t    OTP_DATA3;                               /* 0x1c    Efuse Data3 */
    __I     uint32_t    OTP_DATA4;                               /* 0x20    Efuse Data4 */
    __I     uint32_t    OTP_DATA5;                               /* 0x24    Efuse Data5 */
    __I     uint32_t    OTP_DATA6;                               /* 0x28    Efuse Data6 */
    __I     uint32_t    OTP_DATA7;                               /* 0x2c    Efuse Data7 */
}DEV_CHIP_RegDef;
/****DEV_CHIP end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif

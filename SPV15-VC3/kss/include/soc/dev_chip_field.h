#ifndef __DEV_CHIP_FIELD_H__
#define __DEV_CHIP_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************ID***********************************/
typedef struct{
    __I  uint32_t ID                  : 32;
}DEV_CHIP_ID_Field;
/****DEV_CHIPID end****/

/***********************************OTP_DATA0***********************************/
typedef struct{
    __I  uint32_t DATA                : 32;
}DEV_CHIP_OTP_DATA0_Field;
/****DEV_CHIPOTP_DATA0 end****/

/***********************************OTP_DATA1***********************************/
typedef struct{
    __I  uint32_t DATA                : 32;
}DEV_CHIP_OTP_DATA1_Field;
/****DEV_CHIPOTP_DATA1 end****/

/***********************************OTP_DATA2***********************************/
typedef struct{
    __I  uint32_t DATA                : 32;
}DEV_CHIP_OTP_DATA2_Field;
/****DEV_CHIPOTP_DATA2 end****/

/***********************************OTP_DATA3***********************************/
typedef struct{
    __I  uint32_t DATA                : 32;
}DEV_CHIP_OTP_DATA3_Field;
/****DEV_CHIPOTP_DATA3 end****/

/***********************************OTP_DATA4***********************************/
typedef struct{
    __I  uint32_t DATA                : 32;
}DEV_CHIP_OTP_DATA4_Field;
/****DEV_CHIPOTP_DATA4 end****/

/***********************************OTP_DATA5***********************************/
typedef struct{
    __I  uint32_t DATA                : 32;
}DEV_CHIP_OTP_DATA5_Field;
/****DEV_CHIPOTP_DATA5 end****/

/***********************************OTP_DATA6***********************************/
typedef struct{
    __I  uint32_t DATA                : 32;
}DEV_CHIP_OTP_DATA6_Field;
/****DEV_CHIPOTP_DATA6 end****/

/***********************************OTP_DATA7***********************************/
typedef struct{
    __I  uint32_t DATA                : 32;
}DEV_CHIP_OTP_DATA7_Field;
/****DEV_CHIPOTP_DATA7 end****/

/***********************************DEV_CHIP register***********************************/
typedef struct{
    union
    {
        __I     uint32_t    ID;                                      /* 0x0    Chip ID */
        DEV_CHIP_ID_Field    ID_f;
    };
    uint32_t    RESERVED0[3];
    union
    {
        __I     uint32_t    OTP_DATA0;                               /* 0x10    Efuse Data0 */
        DEV_CHIP_OTP_DATA0_Field    OTP_DATA0_f;
    };
    union
    {
        __I     uint32_t    OTP_DATA1;                               /* 0x14    Efuse Data1 */
        DEV_CHIP_OTP_DATA1_Field    OTP_DATA1_f;
    };
    union
    {
        __I     uint32_t    OTP_DATA2;                               /* 0x18    Efuse Data2 */
        DEV_CHIP_OTP_DATA2_Field    OTP_DATA2_f;
    };
    union
    {
        __I     uint32_t    OTP_DATA3;                               /* 0x1c    Efuse Data3 */
        DEV_CHIP_OTP_DATA3_Field    OTP_DATA3_f;
    };
    union
    {
        __I     uint32_t    OTP_DATA4;                               /* 0x20    Efuse Data4 */
        DEV_CHIP_OTP_DATA4_Field    OTP_DATA4_f;
    };
    union
    {
        __I     uint32_t    OTP_DATA5;                               /* 0x24    Efuse Data5 */
        DEV_CHIP_OTP_DATA5_Field    OTP_DATA5_f;
    };
    union
    {
        __I     uint32_t    OTP_DATA6;                               /* 0x28    Efuse Data6 */
        DEV_CHIP_OTP_DATA6_Field    OTP_DATA6_f;
    };
    union
    {
        __I     uint32_t    OTP_DATA7;                               /* 0x2c    Efuse Data7 */
        DEV_CHIP_OTP_DATA7_Field    OTP_DATA7_f;
    };
}DEV_CHIP_RegDef_f;
/****DEV_CHIP end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif

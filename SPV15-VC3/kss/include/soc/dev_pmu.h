#ifndef __DEV_PMU_H__
#define __DEV_PMU_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************PMU_STATE_CTL***********************************/
#define DEV_PMU_STATE_CTL_STATE_MODE_IMMEDIATELY                (0x0UL<<2)
#define DEV_PMU_STATE_CTL_STATE_MODE_POSTPONE                   (0x1UL<<2)
#define DEV_PMU_STATE_CTL_STATE_MODE_MASK                       (0x1UL<<2)
#define DEV_PMU_STATE_CTL_STATE_SET_ACTIVE                      (0x0UL<<0)
#define DEV_PMU_STATE_CTL_STATE_SET_STANDBY                     (0x1UL<<0)
#define DEV_PMU_STATE_CTL_STATE_SET_HIBERNATE                   (0x2UL<<0)
#define DEV_PMU_STATE_CTL_STATE_SET_MASK                        (0x3UL<<0)
/****PMU_STATE_CTL end****/


/***********************************PMU_PWR_CTL***********************************/
#define DEV_PMU_PWR_CTL_FORCE_IORST_EN_DISABLE                  (0x0UL<<31)
#define DEV_PMU_PWR_CTL_FORCE_IORST_EN_ENABLE                   (0x1UL<<31)
#define DEV_PMU_PWR_CTL_FORCE_IORST_EN_MASK                     (0x1UL<<31)
#define DEV_PMU_PWR_CTL_SEQ_DIV_DN_1                            (0x0UL<<29)
#define DEV_PMU_PWR_CTL_SEQ_DIV_DN_2                            (0x1UL<<29)
#define DEV_PMU_PWR_CTL_SEQ_DIV_DN_4                            (0x2UL<<29)
#define DEV_PMU_PWR_CTL_SEQ_DIV_DN_8                            (0x3UL<<29)
#define DEV_PMU_PWR_CTL_SEQ_DIV_DN_MASK                         (0x3UL<<29)
#define DEV_PMU_PWR_CTL_FORCE_LVSH_EN_DISABLE                   (0x0UL<<28)
#define DEV_PMU_PWR_CTL_FORCE_LVSH_EN_ENABLE                    (0x1UL<<28)
#define DEV_PMU_PWR_CTL_FORCE_LVSH_EN_MASK                      (0x1UL<<28)
#define DEV_PMU_PWR_CTL_FORCE_ISO_EN_DISABLE                    (0x0UL<<27)
#define DEV_PMU_PWR_CTL_FORCE_ISO_EN_ENABLE                     (0x1UL<<27)
#define DEV_PMU_PWR_CTL_FORCE_ISO_EN_MASK                       (0x1UL<<27)
#define DEV_PMU_PWR_CTL_FORCE_VDDQ_EN_DISABLE                   (0x0UL<<26)
#define DEV_PMU_PWR_CTL_FORCE_VDDQ_EN_ENABLE                    (0x1UL<<26)
#define DEV_PMU_PWR_CTL_FORCE_VDDQ_EN_MASK                      (0x1UL<<26)
#define DEV_PMU_PWR_CTL_FORCE_NORNSS_PU_DISABLE                 (0x0UL<<25)
#define DEV_PMU_PWR_CTL_FORCE_NORNSS_PU_ENABLE                  (0x1UL<<25)
#define DEV_PMU_PWR_CTL_FORCE_NORNSS_PU_MASK                    (0x1UL<<25)
#define DEV_PMU_PWR_CTL_FORCE_CLK_EN_DISABLE                    (0x0UL<<24)
#define DEV_PMU_PWR_CTL_FORCE_CLK_EN_ENABLE                     (0x1UL<<24)
#define DEV_PMU_PWR_CTL_FORCE_CLK_EN_MASK                       (0x1UL<<24)
#define DEV_PMU_PWR_CTL_FORCE_DET_EN_DISABLE                    (0x0UL<<23)
#define DEV_PMU_PWR_CTL_FORCE_DET_EN_ENABLE                     (0x1UL<<23)
#define DEV_PMU_PWR_CTL_FORCE_DET_EN_MASK                       (0x1UL<<23)
#define DEV_PMU_PWR_CTL_FORCE_OSC_EN_DISABLE                    (0x0UL<<22)
#define DEV_PMU_PWR_CTL_FORCE_OSC_EN_ENABLE                     (0x1UL<<22)
#define DEV_PMU_PWR_CTL_FORCE_OSC_EN_MASK                       (0x1UL<<22)
#define DEV_PMU_PWR_CTL_FORCE_BGR_EN_DISABLE                    (0x0UL<<21)
#define DEV_PMU_PWR_CTL_FORCE_BGR_EN_ENABLE                     (0x1UL<<21)
#define DEV_PMU_PWR_CTL_FORCE_BGR_EN_MASK                       (0x1UL<<21)
#define DEV_PMU_PWR_CTL_FORCE_AVCC_EN_DISABLE                   (0x0UL<<20)
#define DEV_PMU_PWR_CTL_FORCE_AVCC_EN_ENABLE                    (0x1UL<<20)
#define DEV_PMU_PWR_CTL_FORCE_AVCC_EN_MASK                      (0x1UL<<20)
#define DEV_PMU_PWR_CTL_FORCE_NORVCC_EN_DISABLE                 (0x0UL<<19)
#define DEV_PMU_PWR_CTL_FORCE_NORVCC_EN_ENABLE                  (0x1UL<<19)
#define DEV_PMU_PWR_CTL_FORCE_NORVCC_EN_MASK                    (0x1UL<<19)
#define DEV_PMU_PWR_CTL_FORCE_IOVCC_EN_DISABLE                  (0x0UL<<18)
#define DEV_PMU_PWR_CTL_FORCE_IOVCC_EN_ENABLE                   (0x1UL<<18)
#define DEV_PMU_PWR_CTL_FORCE_IOVCC_EN_MASK                     (0x1UL<<18)
#define DEV_PMU_PWR_CTL_FORCE_SVDD_EN_DISABLE                   (0x0UL<<17)
#define DEV_PMU_PWR_CTL_FORCE_SVDD_EN_ENABLE                    (0x1UL<<17)
#define DEV_PMU_PWR_CTL_FORCE_SVDD_EN_MASK                      (0x1UL<<17)
#define DEV_PMU_PWR_CTL_FORCE_DVDD_EN_DISABLE                   (0x0UL<<16)
#define DEV_PMU_PWR_CTL_FORCE_DVDD_EN_ENABLE                    (0x1UL<<16)
#define DEV_PMU_PWR_CTL_FORCE_DVDD_EN_MASK                      (0x1UL<<16)
#define DEV_PMU_PWR_CTL_NORM_IORST_EN_DISABLE                   (0x0UL<<15)
#define DEV_PMU_PWR_CTL_NORM_IORST_EN_ENABLE                    (0x1UL<<15)
#define DEV_PMU_PWR_CTL_NORM_IORST_EN_MASK                      (0x1UL<<15)
#define DEV_PMU_PWR_CTL_SEQ_DIV_UP_1                            (0x0UL<<13)
#define DEV_PMU_PWR_CTL_SEQ_DIV_UP_2                            (0x1UL<<13)
#define DEV_PMU_PWR_CTL_SEQ_DIV_UP_4                            (0x2UL<<13)
#define DEV_PMU_PWR_CTL_SEQ_DIV_UP_8                            (0x3UL<<13)
#define DEV_PMU_PWR_CTL_SEQ_DIV_UP_MASK                         (0x3UL<<13)
#define DEV_PMU_PWR_CTL_NORM_LVSH_EN_DISABLE                    (0x0UL<<12)
#define DEV_PMU_PWR_CTL_NORM_LVSH_EN_ENABLE                     (0x1UL<<12)
#define DEV_PMU_PWR_CTL_NORM_LVSH_EN_MASK                       (0x1UL<<12)
#define DEV_PMU_PWR_CTL_STBY_NORVCC_EN_DISABLE                  (0x0UL<<11)
#define DEV_PMU_PWR_CTL_STBY_NORVCC_EN_ENABLE                   (0x1UL<<11)
#define DEV_PMU_PWR_CTL_STBY_NORVCC_EN_MASK                     (0x1UL<<11)
#define DEV_PMU_PWR_CTL_NORM_VDDQ_EN_DISABLE                    (0x0UL<<10)
#define DEV_PMU_PWR_CTL_NORM_VDDQ_EN_ENABLE                     (0x1UL<<10)
#define DEV_PMU_PWR_CTL_NORM_VDDQ_EN_MASK                       (0x1UL<<10)
#define DEV_PMU_PWR_CTL_HIBE_NORNSS_PU_DISABLE                  (0x0UL<<9)
#define DEV_PMU_PWR_CTL_HIBE_NORNSS_PU_ENABLE                   (0x1UL<<9)
#define DEV_PMU_PWR_CTL_HIBE_NORNSS_PU_MASK                     (0x1UL<<9)
#define DEV_PMU_PWR_CTL_NORM_CLK_EN_DISABLE                     (0x0UL<<8)
#define DEV_PMU_PWR_CTL_NORM_CLK_EN_ENABLE                      (0x1UL<<8)
#define DEV_PMU_PWR_CTL_NORM_CLK_EN_MASK                        (0x1UL<<8)
#define DEV_PMU_PWR_CTL_NORM_DET_EN_DISABLE                     (0x0UL<<7)
#define DEV_PMU_PWR_CTL_NORM_DET_EN_ENABLE                      (0x1UL<<7)
#define DEV_PMU_PWR_CTL_NORM_DET_EN_MASK                        (0x1UL<<7)
#define DEV_PMU_PWR_CTL_NORM_OSC_EN_DISABLE                     (0x0UL<<6)
#define DEV_PMU_PWR_CTL_NORM_OSC_EN_ENABLE                      (0x1UL<<6)
#define DEV_PMU_PWR_CTL_NORM_OSC_EN_MASK                        (0x1UL<<6)
#define DEV_PMU_PWR_CTL_NORM_BGR_EN_DISABLE                     (0x0UL<<5)
#define DEV_PMU_PWR_CTL_NORM_BGR_EN_ENABLE                      (0x1UL<<5)
#define DEV_PMU_PWR_CTL_NORM_BGR_EN_MASK                        (0x1UL<<5)
#define DEV_PMU_PWR_CTL_NORM_AVCC_EN_DISABLE                    (0x0UL<<4)
#define DEV_PMU_PWR_CTL_NORM_AVCC_EN_ENABLE                     (0x1UL<<4)
#define DEV_PMU_PWR_CTL_NORM_AVCC_EN_MASK                       (0x1UL<<4)
#define DEV_PMU_PWR_CTL_NORM_NORVCC_EN_DISABLE                  (0x0UL<<3)
#define DEV_PMU_PWR_CTL_NORM_NORVCC_EN_ENABLE                   (0x1UL<<3)
#define DEV_PMU_PWR_CTL_NORM_NORVCC_EN_MASK                     (0x1UL<<3)
#define DEV_PMU_PWR_CTL_NORM_IOVCC_EN_DISABLE                   (0x0UL<<2)
#define DEV_PMU_PWR_CTL_NORM_IOVCC_EN_ENABLE                    (0x1UL<<2)
#define DEV_PMU_PWR_CTL_NORM_IOVCC_EN_MASK                      (0x1UL<<2)
#define DEV_PMU_PWR_CTL_NORM_SVDD_EN_DISABLE                    (0x0UL<<1)
#define DEV_PMU_PWR_CTL_NORM_SVDD_EN_ENABLE                     (0x1UL<<1)
#define DEV_PMU_PWR_CTL_NORM_SVDD_EN_MASK                       (0x1UL<<1)
#define DEV_PMU_PWR_CTL_NORM_DVDD_EN_DISABLE                    (0x0UL<<0)
#define DEV_PMU_PWR_CTL_NORM_DVDD_EN_ENABLE                     (0x1UL<<0)
#define DEV_PMU_PWR_CTL_NORM_DVDD_EN_MASK                       (0x1UL<<0)
/****PMU_PWR_CTL end****/


/***********************************PMU_VOLT_CTL***********************************/
#define DEV_PMU_VOLT_CTL_DVDD_VOLT_0_90V                        (0x0UL<<8)
#define DEV_PMU_VOLT_CTL_DVDD_VOLT_1_05V                        (0x1UL<<8)
#define DEV_PMU_VOLT_CTL_DVDD_VOLT_1_20V                        (0x2UL<<8)
#define DEV_PMU_VOLT_CTL_DVDD_VOLT_1_35V                        (0x3UL<<8)
#define DEV_PMU_VOLT_CTL_DVDD_VOLT_MASK                         (0x3UL<<8)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_1_8V                          (0x0UL<<4)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_2_0V                          (0x1UL<<4)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_2_2V                          (0x2UL<<4)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_2_4V                          (0x3UL<<4)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_2_6V                          (0x4UL<<4)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_2_8V                          (0x5UL<<4)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_3_0V                          (0x6UL<<4)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_3_2V                          (0x7UL<<4)
#define DEV_PMU_VOLT_CTL_AVCC_SEL_MASK                          (0x7UL<<4)
#define DEV_PMU_VOLT_CTL_SIOVCC_SEL_3_0                         (0x0UL<<3)
#define DEV_PMU_VOLT_CTL_SIOVCC_SEL_2_2                         (0x1UL<<3)
#define DEV_PMU_VOLT_CTL_SIOVCC_SEL_MASK                        (0x1UL<<3)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_2_0V                        (0x0UL<<0)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_2_2V                        (0x1UL<<0)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_2_4V                        (0x2UL<<0)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_2_6V                        (0x3UL<<0)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_2_8V                        (0x4UL<<0)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_3_0V                        (0x5UL<<0)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_3_2V                        (0x6UL<<0)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_3_4V                        (0x7UL<<0)
#define DEV_PMU_VOLT_CTL_IOVCC_VOLT_MASK                        (0x7UL<<0)
/****PMU_VOLT_CTL end****/


/***********************************PMU_ALARM_CTL***********************************/
#define DEV_PMU_ALARM_CTL_PMU_32K_ON_DISABLE                    (0x0UL<<11)
#define DEV_PMU_ALARM_CTL_PMU_32K_ON_ENABLE                     (0x1UL<<11)
#define DEV_PMU_ALARM_CTL_PMU_32K_ON_MASK                       (0x1UL<<11)
#define DEV_PMU_ALARM_CTL_OSC_PMU_ON_DISABLE                    (0x0UL<<10)
#define DEV_PMU_ALARM_CTL_OSC_PMU_ON_ENABLE                     (0x1UL<<10)
#define DEV_PMU_ALARM_CTL_OSC_PMU_ON_MASK                       (0x1UL<<10)
#define DEV_PMU_ALARM_CTL_DET_TIME_1MS                          (0x0UL<<8)
#define DEV_PMU_ALARM_CTL_DET_TIME_2MS                          (0x1UL<<8)
#define DEV_PMU_ALARM_CTL_DET_TIME_4MS                          (0x2UL<<8)
#define DEV_PMU_ALARM_CTL_DET_TIME_8MS                          (0x3UL<<8)
#define DEV_PMU_ALARM_CTL_DET_TIME_MASK                         (0x3UL<<8)
#define DEV_PMU_ALARM_CTL_ALARM_DET_DISABLE                     (0x0UL<<7)
#define DEV_PMU_ALARM_CTL_ALARM_DET_ENABLE                      (0x1UL<<7)
#define DEV_PMU_ALARM_CTL_ALARM_DET_MASK                        (0x1UL<<7)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_10MS                       (0x0UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_25MS                       (0x1UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_50MS                       (0x2UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_100MS                      (0x3UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_250MS                      (0x4UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_500MS                      (0x5UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_1S                         (0x6UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_2S                         (0x7UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_TIME_MASK                       (0x7UL<<4)
#define DEV_PMU_ALARM_CTL_ALARM_ON_DISABLE                      (0x0UL<<1)
#define DEV_PMU_ALARM_CTL_ALARM_ON_ENABLE                       (0x1UL<<1)
#define DEV_PMU_ALARM_CTL_ALARM_ON_MASK                         (0x1UL<<1)
#define DEV_PMU_ALARM_CTL_ALARM_EN_DISABLE                      (0x0UL<<0)
#define DEV_PMU_ALARM_CTL_ALARM_EN_ENABLE                       (0x1UL<<0)
#define DEV_PMU_ALARM_CTL_ALARM_EN_MASK                         (0x1UL<<0)
/****PMU_ALARM_CTL end****/


/***********************************PMU_TRIM_CTL***********************************/
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_092_173KHZ                (0x0UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_090_832KHZ                (0x1UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_089_438KHZ                (0x2UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_088_091KHZ                (0x3UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_086_690KHZ                (0x4UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_085_336KHZ                (0x5UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_083_987KHZ                (0x6UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_082_645KHZ                (0x7UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_081_296KHZ                (0x8UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_079_957KHZ                (0x9UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_078_570KHZ                (0xaUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_077_208KHZ                (0xbUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_075_805KHZ                (0xcUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_074_431KHZ                (0xdUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_072_999KHZ                (0xeUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_071_619KHZ                (0xfUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_070_168KHZ                (0x10UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_068_776KHZ                (0x11UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_067_337KHZ                (0x12UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_065_927KHZ                (0x13UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_064_470KHZ                (0x14UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_063_052KHZ                (0x15UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_061_589KHZ                (0x16UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_060_162KHZ                (0x17UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_058_686KHZ                (0x18UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_057_249KHZ                (0x19UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_055_753KHZ                (0x1aUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_054_297KHZ                (0x1bUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_052_794KHZ                (0x1cUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_051_333KHZ                (0x1dUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_049_814KHZ                (0x1eUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_048_343KHZ                (0x1fUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_049_107KHZ                (0x20UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_048_352KHZ                (0x21UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_047_603KHZ                (0x22UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_046_844KHZ                (0x23UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_046_089KHZ                (0x24UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_045_321KHZ                (0x25UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_044_557KHZ                (0x26UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_043_799KHZ                (0x27UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_043_042KHZ                (0x28UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_042_274KHZ                (0x29UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_041_516KHZ                (0x2aUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_040_776KHZ                (0x2bUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_040_011KHZ                (0x2cUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_039_278KHZ                (0x2dUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_038_531KHZ                (0x2eUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_037_775KHZ                (0x2fUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_037_064KHZ                (0x30UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_036_285KHZ                (0x31UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_035_566KHZ                (0x32UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_034_839KHZ                (0x33UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_034_100KHZ                (0x34UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_033_343KHZ                (0x35UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_032_591KHZ                (0x36UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_031_823KHZ                (0x37UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_031_068KHZ                (0x38UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_030_305KHZ                (0x39UL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_029_543KHZ                (0x3aUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_028_768KHZ                (0x3bUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_027_991KHZ                (0x3cUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_027_210KHZ                (0x3dUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_026_433KHZ                (0x3eUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_025_643KHZ                (0x3fUL<<8)
#define DEV_PMU_TRIM_CTL_OSC_PMU_TRIM_MASK                      (0x3fUL<<8)
#define DEV_PMU_TRIM_CTL_LPV_TRIM_3_0V                          (0x0UL<<4)
#define DEV_PMU_TRIM_CTL_LPV_TRIM_3_2V                          (0x1UL<<4)
#define DEV_PMU_TRIM_CTL_LPV_TRIM_MASK                          (0x1UL<<4)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_225V                        (0x0UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_221V                        (0x1UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_218V                        (0x2UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_215V                        (0x3UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_212V                        (0x4UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_208V                        (0x5UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_205V                        (0x6UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_202V                        (0x7UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_198V                        (0x8UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_195V                        (0x9UL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_192V                        (0xaUL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_189V                        (0xbUL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_185V                        (0xcUL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_182V                        (0xdUL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_179V                        (0xeUL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_1_176V                        (0xfUL<<0)
#define DEV_PMU_TRIM_CTL_BGR_TRIM_MASK                          (0xfUL<<0)
/****PMU_TRIM_CTL end****/


/***********************************PMU_LVD_CTL***********************************/
#define DEV_PMU_LVD_CTL_LVD_POL_HIGH                            (0x0UL<<8)
#define DEV_PMU_LVD_CTL_LVD_POL_LOW                             (0x1UL<<8)
#define DEV_PMU_LVD_CTL_LVD_POL_RISE                            (0x2UL<<8)
#define DEV_PMU_LVD_CTL_LVD_POL_FALL                            (0x3UL<<8)
#define DEV_PMU_LVD_CTL_LVD_POL_MASK                            (0x3UL<<8)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_0_32K                      (0x0UL<<4)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_1_32K                      (0x1UL<<4)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_3_32K                      (0x2UL<<4)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_7_32K                      (0x3UL<<4)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_15_32K                     (0x4UL<<4)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_31_32K                     (0x5UL<<4)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_63_32K                     (0x6UL<<4)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_127_32K                    (0x7UL<<4)
#define DEV_PMU_LVD_CTL_LVD_DEB_TIME_MASK                       (0x7UL<<4)
#define DEV_PMU_LVD_CTL_LVD_VOLT_2_0V                           (0x0UL<<1)
#define DEV_PMU_LVD_CTL_LVD_VOLT_2_2V                           (0x1UL<<1)
#define DEV_PMU_LVD_CTL_LVD_VOLT_2_4V                           (0x2UL<<1)
#define DEV_PMU_LVD_CTL_LVD_VOLT_2_6V                           (0x3UL<<1)
#define DEV_PMU_LVD_CTL_LVD_VOLT_2_8V                           (0x4UL<<1)
#define DEV_PMU_LVD_CTL_LVD_VOLT_3_0V                           (0x5UL<<1)
#define DEV_PMU_LVD_CTL_LVD_VOLT_3_2V                           (0x6UL<<1)
#define DEV_PMU_LVD_CTL_LVD_VOLT_3_4V                           (0x7UL<<1)
#define DEV_PMU_LVD_CTL_LVD_VOLT_MASK                           (0x7UL<<1)
#define DEV_PMU_LVD_CTL_LVD_EN_DISABLE                          (0x0UL<<0)
#define DEV_PMU_LVD_CTL_LVD_EN_ENABLE                           (0x1UL<<0)
#define DEV_PMU_LVD_CTL_LVD_EN_MASK                             (0x1UL<<0)
/****PMU_LVD_CTL end****/


/***********************************PMU_LVR_CTL***********************************/
#define DEV_PMU_LVR_CTL_LVR_EFUSE_EN_DISABLE                    (0x0UL<<12)
#define DEV_PMU_LVR_CTL_LVR_EFUSE_EN_ENABLE                     (0x1UL<<12)
#define DEV_PMU_LVR_CTL_LVR_EFUSE_EN_MASK                       (0x1UL<<12)
#define DEV_PMU_LVR_CTL_LVR_LVSH_EN_DISABLE                     (0x0UL<<11)
#define DEV_PMU_LVR_CTL_LVR_LVSH_EN_ENABLE                      (0x1UL<<11)
#define DEV_PMU_LVR_CTL_LVR_LVSH_EN_MASK                        (0x1UL<<11)
#define DEV_PMU_LVR_CTL_LVR_EXT_EN_DISABLE                      (0x0UL<<10)
#define DEV_PMU_LVR_CTL_LVR_EXT_EN_ENABLE                       (0x1UL<<10)
#define DEV_PMU_LVR_CTL_LVR_EXT_EN_MASK                         (0x1UL<<10)
#define DEV_PMU_LVR_CTL_LVR_RST_PMU_DISABLE                     (0x0UL<<9)
#define DEV_PMU_LVR_CTL_LVR_RST_PMU_ENABLE                      (0x1UL<<9)
#define DEV_PMU_LVR_CTL_LVR_RST_PMU_MASK                        (0x1UL<<9)
#define DEV_PMU_LVR_CTL_LVR_RST_SYS_DISABLE                     (0x0UL<<8)
#define DEV_PMU_LVR_CTL_LVR_RST_SYS_ENABLE                      (0x1UL<<8)
#define DEV_PMU_LVR_CTL_LVR_RST_SYS_MASK                        (0x1UL<<8)
#define DEV_PMU_LVR_CTL_LVR_POL_HIGH                            (0x0UL<<7)
#define DEV_PMU_LVR_CTL_LVR_POL_RISE                            (0x1UL<<7)
#define DEV_PMU_LVR_CTL_LVR_POL_MASK                            (0x1UL<<7)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_0_32K                      (0x0UL<<4)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_1_32K                      (0x1UL<<4)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_3_32K                      (0x2UL<<4)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_7_32K                      (0x3UL<<4)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_15_32K                     (0x4UL<<4)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_31_32K                     (0x5UL<<4)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_63_32K                     (0x6UL<<4)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_127_32K                    (0x7UL<<4)
#define DEV_PMU_LVR_CTL_LVR_DEB_TIME_MASK                       (0x7UL<<4)
#define DEV_PMU_LVR_CTL_LVR_VOLT_2_0V                           (0x0UL<<1)
#define DEV_PMU_LVR_CTL_LVR_VOLT_2_2V                           (0x1UL<<1)
#define DEV_PMU_LVR_CTL_LVR_VOLT_2_4V                           (0x2UL<<1)
#define DEV_PMU_LVR_CTL_LVR_VOLT_2_6V                           (0x3UL<<1)
#define DEV_PMU_LVR_CTL_LVR_VOLT_2_8V                           (0x4UL<<1)
#define DEV_PMU_LVR_CTL_LVR_VOLT_3_0V                           (0x5UL<<1)
#define DEV_PMU_LVR_CTL_LVR_VOLT_3_2V                           (0x6UL<<1)
#define DEV_PMU_LVR_CTL_LVR_VOLT_3_4V                           (0x7UL<<1)
#define DEV_PMU_LVR_CTL_LVR_VOLT_MASK                           (0x7UL<<1)
#define DEV_PMU_LVR_CTL_LVR_EN_DISABLE                          (0x0UL<<0)
#define DEV_PMU_LVR_CTL_LVR_EN_ENABLE                           (0x1UL<<0)
#define DEV_PMU_LVR_CTL_LVR_EN_MASK                             (0x1UL<<0)
/****PMU_LVR_CTL end****/


/***********************************PMU_INT_EN***********************************/
#define DEV_PMU_INT_EN_RCL_INT_DISABLE                          (0x0UL<<7)
#define DEV_PMU_INT_EN_RCL_INT_ENABLE                           (0x1UL<<7)
#define DEV_PMU_INT_EN_RCL_INT_MASK                             (0x1UL<<7)
#define DEV_PMU_INT_EN_LVR_INT_DISABLE                          (0x0UL<<6)
#define DEV_PMU_INT_EN_LVR_INT_ENABLE                           (0x1UL<<6)
#define DEV_PMU_INT_EN_LVR_INT_MASK                             (0x1UL<<6)
#define DEV_PMU_INT_EN_LVD_INT_DISABLE                          (0x0UL<<5)
#define DEV_PMU_INT_EN_LVD_INT_ENABLE                           (0x1UL<<5)
#define DEV_PMU_INT_EN_LVD_INT_MASK                             (0x1UL<<5)
#define DEV_PMU_INT_EN_ALARM_INT_DISABLE                        (0x0UL<<4)
#define DEV_PMU_INT_EN_ALARM_INT_ENABLE                         (0x1UL<<4)
#define DEV_PMU_INT_EN_ALARM_INT_MASK                           (0x1UL<<4)
#define DEV_PMU_INT_EN_ONOFF3_INT_DISABLE                       (0x0UL<<3)
#define DEV_PMU_INT_EN_ONOFF3_INT_ENABLE                        (0x1UL<<3)
#define DEV_PMU_INT_EN_ONOFF3_INT_MASK                          (0x1UL<<3)
#define DEV_PMU_INT_EN_ONOFF2_INT_DISABLE                       (0x0UL<<2)
#define DEV_PMU_INT_EN_ONOFF2_INT_ENABLE                        (0x1UL<<2)
#define DEV_PMU_INT_EN_ONOFF2_INT_MASK                          (0x1UL<<2)
#define DEV_PMU_INT_EN_ONOFF1_INT_DISABLE                       (0x0UL<<1)
#define DEV_PMU_INT_EN_ONOFF1_INT_ENABLE                        (0x1UL<<1)
#define DEV_PMU_INT_EN_ONOFF1_INT_MASK                          (0x1UL<<1)
#define DEV_PMU_INT_EN_ONOFF0_INT_DISABLE                       (0x0UL<<0)
#define DEV_PMU_INT_EN_ONOFF0_INT_ENABLE                        (0x1UL<<0)
#define DEV_PMU_INT_EN_ONOFF0_INT_MASK                          (0x1UL<<0)
/****PMU_INT_EN end****/


/***********************************PMU_WAK_EN***********************************/
#define DEV_PMU_WAK_EN_ALARM_WAK_DISABLE                        (0x0UL<<6)
#define DEV_PMU_WAK_EN_ALARM_WAK_ENABLE                         (0x1UL<<6)
#define DEV_PMU_WAK_EN_ALARM_WAK_MASK                           (0x1UL<<6)
#define DEV_PMU_WAK_EN_LVR_WAK_DISABLE                          (0x0UL<<5)
#define DEV_PMU_WAK_EN_LVR_WAK_ENABLE                           (0x1UL<<5)
#define DEV_PMU_WAK_EN_LVR_WAK_MASK                             (0x1UL<<5)
#define DEV_PMU_WAK_EN_LVD_WAK_DISABLE                          (0x0UL<<4)
#define DEV_PMU_WAK_EN_LVD_WAK_ENABLE                           (0x1UL<<4)
#define DEV_PMU_WAK_EN_LVD_WAK_MASK                             (0x1UL<<4)
#define DEV_PMU_WAK_EN_ONOFF3_WAK_DISABLE                       (0x0UL<<3)
#define DEV_PMU_WAK_EN_ONOFF3_WAK_ENABLE                        (0x1UL<<3)
#define DEV_PMU_WAK_EN_ONOFF3_WAK_MASK                          (0x1UL<<3)
#define DEV_PMU_WAK_EN_ONOFF2_WAK_DISABLE                       (0x0UL<<2)
#define DEV_PMU_WAK_EN_ONOFF2_WAK_ENABLE                        (0x1UL<<2)
#define DEV_PMU_WAK_EN_ONOFF2_WAK_MASK                          (0x1UL<<2)
#define DEV_PMU_WAK_EN_ONOFF1_WAK_DISABLE                       (0x0UL<<1)
#define DEV_PMU_WAK_EN_ONOFF1_WAK_ENABLE                        (0x1UL<<1)
#define DEV_PMU_WAK_EN_ONOFF1_WAK_MASK                          (0x1UL<<1)
#define DEV_PMU_WAK_EN_ONOFF0_WAK_DISABLE                       (0x0UL<<0)
#define DEV_PMU_WAK_EN_ONOFF0_WAK_ENABLE                        (0x1UL<<0)
#define DEV_PMU_WAK_EN_ONOFF0_WAK_MASK                          (0x1UL<<0)
/****PMU_WAK_EN end****/


/***********************************PMU_PEND***********************************/
#define DEV_PMU_PEND_EFUSE_PEND_NOTINIT                         (0x0UL<<8)
#define DEV_PMU_PEND_EFUSE_PEND_INIT                            (0x1UL<<8)
#define DEV_PMU_PEND_EFUSE_PEND_MASK                            (0x1UL<<8)
#define DEV_PMU_PEND_RCL_PEND_NOTHAPPEN                         (0x0UL<<7)
#define DEV_PMU_PEND_RCL_PEND_HAPPEN                            (0x1UL<<7)
#define DEV_PMU_PEND_RCL_PEND_MASK                              (0x1UL<<7)
#define DEV_PMU_PEND_ALARM_PEND_NOTHAPPEN                       (0x0UL<<6)
#define DEV_PMU_PEND_ALARM_PEND_HAPPEN                          (0x1UL<<6)
#define DEV_PMU_PEND_ALARM_PEND_MASK                            (0x1UL<<6)
#define DEV_PMU_PEND_LVR_PEND_NOTHAPPEN                         (0x0UL<<5)
#define DEV_PMU_PEND_LVR_PEND_HAPPEN                            (0x1UL<<5)
#define DEV_PMU_PEND_LVR_PEND_MASK                              (0x1UL<<5)
#define DEV_PMU_PEND_LVD_PEND_NOTHAPPEN                         (0x0UL<<4)
#define DEV_PMU_PEND_LVD_PEND_HAPPEN                            (0x1UL<<4)
#define DEV_PMU_PEND_LVD_PEND_MASK                              (0x1UL<<4)
#define DEV_PMU_PEND_ONOFF3_PEND_NOTHAPPEN                      (0x0UL<<3)
#define DEV_PMU_PEND_ONOFF3_PEND_HAPPEN                         (0x1UL<<3)
#define DEV_PMU_PEND_ONOFF3_PEND_MASK                           (0x1UL<<3)
#define DEV_PMU_PEND_ONOFF2_PEND_NOTHAPPEN                      (0x0UL<<2)
#define DEV_PMU_PEND_ONOFF2_PEND_HAPPEN                         (0x1UL<<2)
#define DEV_PMU_PEND_ONOFF2_PEND_MASK                           (0x1UL<<2)
#define DEV_PMU_PEND_ONOFF1_PEND_NOTHAPPEN                      (0x0UL<<1)
#define DEV_PMU_PEND_ONOFF1_PEND_HAPPEN                         (0x1UL<<1)
#define DEV_PMU_PEND_ONOFF1_PEND_MASK                           (0x1UL<<1)
#define DEV_PMU_PEND_ONOFF0_PEND_NOTHAPPEN                      (0x0UL<<0)
#define DEV_PMU_PEND_ONOFF0_PEND_HAPPEN                         (0x1UL<<0)
#define DEV_PMU_PEND_ONOFF0_PEND_MASK                           (0x1UL<<0)
/****PMU_PEND end****/


/***********************************PMU_STAT***********************************/
#define DEV_PMU_STAT_LVD_DEB_LVDNOTHAPPEN                       (0x0UL<<9)
#define DEV_PMU_STAT_LVD_DEB_LVDHAPPEN                          (0x1UL<<9)
#define DEV_PMU_STAT_LVD_DEB_MASK                               (0x1UL<<9)
#define DEV_PMU_STAT_LVD_OUT_LVDNOTHAPPEN                       (0x0UL<<8)
#define DEV_PMU_STAT_LVD_OUT_LVDHAPPEN                          (0x1UL<<8)
#define DEV_PMU_STAT_LVD_OUT_MASK                               (0x1UL<<8)
#define DEV_PMU_STAT_ONOFF3_DEB_ONOFFPRESS                      (0x0UL<<7)
#define DEV_PMU_STAT_ONOFF3_DEB_ONOFFRELEASE                    (0x1UL<<7)
#define DEV_PMU_STAT_ONOFF3_DEB_MASK                            (0x1UL<<7)
#define DEV_PMU_STAT_ONOFF3_OUT_ONOFFPRESS                      (0x0UL<<6)
#define DEV_PMU_STAT_ONOFF3_OUT_ONOFFRELEASE                    (0x1UL<<6)
#define DEV_PMU_STAT_ONOFF3_OUT_MASK                            (0x1UL<<6)
#define DEV_PMU_STAT_ONOFF2_DEB_ONOFFPRESS                      (0x0UL<<5)
#define DEV_PMU_STAT_ONOFF2_DEB_ONOFFRELEASE                    (0x1UL<<5)
#define DEV_PMU_STAT_ONOFF2_DEB_MASK                            (0x1UL<<5)
#define DEV_PMU_STAT_ONOFF2_OUT_ONOFFPRESS                      (0x0UL<<4)
#define DEV_PMU_STAT_ONOFF2_OUT_ONOFFRELEASE                    (0x1UL<<4)
#define DEV_PMU_STAT_ONOFF2_OUT_MASK                            (0x1UL<<4)
#define DEV_PMU_STAT_ONOFF1_DEB_ONOFFPRESS                      (0x0UL<<3)
#define DEV_PMU_STAT_ONOFF1_DEB_ONOFFRELEASE                    (0x1UL<<3)
#define DEV_PMU_STAT_ONOFF1_DEB_MASK                            (0x1UL<<3)
#define DEV_PMU_STAT_ONOFF1_OUT_ONOFFPRESS                      (0x0UL<<2)
#define DEV_PMU_STAT_ONOFF1_OUT_ONOFFRELEASE                    (0x1UL<<2)
#define DEV_PMU_STAT_ONOFF1_OUT_MASK                            (0x1UL<<2)
#define DEV_PMU_STAT_ONOFF0_DEB_ONOFFPRESS                      (0x0UL<<1)
#define DEV_PMU_STAT_ONOFF0_DEB_ONOFFRELEASE                    (0x1UL<<1)
#define DEV_PMU_STAT_ONOFF0_DEB_MASK                            (0x1UL<<1)
#define DEV_PMU_STAT_ONOFF0_OUT_ONOFFPRESS                      (0x0UL<<0)
#define DEV_PMU_STAT_ONOFF0_OUT_ONOFFRELEASE                    (0x1UL<<0)
#define DEV_PMU_STAT_ONOFF0_OUT_MASK                            (0x1UL<<0)
/****PMU_STAT end****/


/***********************************PMU_ONOFF0_CTL***********************************/
#define DEV_PMU_ONOFF0_CTL_ONOFF_OP_AND                         (0x0UL<<7)
#define DEV_PMU_ONOFF0_CTL_ONOFF_OP_OR                          (0x1UL<<7)
#define DEV_PMU_ONOFF0_CTL_ONOFF_OP_MASK                        (0x1UL<<7)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_32US                      (0x0UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_64US                      (0x1UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_128US                     (0x2UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_256US                     (0x3UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_512US                     (0x4UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_1024US                    (0x5UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_2048US                    (0x6UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_4096US                    (0x7UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_TIME_MASK                      (0x7UL<<4)
#define DEV_PMU_ONOFF0_CTL_ONOFF_EDGE_FALL                      (0x0UL<<2)
#define DEV_PMU_ONOFF0_CTL_ONOFF_EDGE_RISE                      (0x1UL<<2)
#define DEV_PMU_ONOFF0_CTL_ONOFF_EDGE_LOW                       (0x2UL<<2)
#define DEV_PMU_ONOFF0_CTL_ONOFF_EDGE_HIGH                      (0x3UL<<2)
#define DEV_PMU_ONOFF0_CTL_ONOFF_EDGE_MASK                      (0x3UL<<2)
#define DEV_PMU_ONOFF0_CTL_ONOFF_ON_OFF                         (0x0UL<<1)
#define DEV_PMU_ONOFF0_CTL_ONOFF_ON_ON                          (0x1UL<<1)
#define DEV_PMU_ONOFF0_CTL_ONOFF_ON_MASK                        (0x1UL<<1)
#define DEV_PMU_ONOFF0_CTL_ONOFF_RUN_DISABLE                    (0x0UL<<0)
#define DEV_PMU_ONOFF0_CTL_ONOFF_RUN_ENABLE                     (0x1UL<<0)
#define DEV_PMU_ONOFF0_CTL_ONOFF_RUN_MASK                       (0x1UL<<0)
/****PMU_ONOFF0_CTL end****/


/***********************************PMU_ONOFF0_SEL***********************************/
#define DEV_PMU_ONOFF0_SEL_GPIO_SEL_MASK                        (0xffffffUL<<0)
/****PMU_ONOFF0_SEL end****/


/***********************************PMU_ONOFF1_CTL***********************************/
#define DEV_PMU_ONOFF1_CTL_ONOFF_OP_AND                         (0x0UL<<7)
#define DEV_PMU_ONOFF1_CTL_ONOFF_OP_OR                          (0x1UL<<7)
#define DEV_PMU_ONOFF1_CTL_ONOFF_OP_MASK                        (0x1UL<<7)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_32US                      (0x0UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_64US                      (0x1UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_128US                     (0x2UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_256US                     (0x3UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_512US                     (0x4UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_1024US                    (0x5UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_2048US                    (0x6UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_4096US                    (0x7UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_TIME_MASK                      (0x7UL<<4)
#define DEV_PMU_ONOFF1_CTL_ONOFF_EDGE_FALL                      (0x0UL<<2)
#define DEV_PMU_ONOFF1_CTL_ONOFF_EDGE_RISE                      (0x1UL<<2)
#define DEV_PMU_ONOFF1_CTL_ONOFF_EDGE_LOW                       (0x2UL<<2)
#define DEV_PMU_ONOFF1_CTL_ONOFF_EDGE_HIGH                      (0x3UL<<2)
#define DEV_PMU_ONOFF1_CTL_ONOFF_EDGE_MASK                      (0x3UL<<2)
#define DEV_PMU_ONOFF1_CTL_ONOFF_ON_OFF                         (0x0UL<<1)
#define DEV_PMU_ONOFF1_CTL_ONOFF_ON_ON                          (0x1UL<<1)
#define DEV_PMU_ONOFF1_CTL_ONOFF_ON_MASK                        (0x1UL<<1)
#define DEV_PMU_ONOFF1_CTL_ONOFF_RUN_DISABLE                    (0x0UL<<0)
#define DEV_PMU_ONOFF1_CTL_ONOFF_RUN_ENABLE                     (0x1UL<<0)
#define DEV_PMU_ONOFF1_CTL_ONOFF_RUN_MASK                       (0x1UL<<0)
/****PMU_ONOFF1_CTL end****/


/***********************************PMU_ONOFF1_SEL***********************************/
#define DEV_PMU_ONOFF1_SEL_GPIO_SEL_MASK                        (0xffffffUL<<0)
/****PMU_ONOFF1_SEL end****/


/***********************************PMU_ONOFF2_CTL***********************************/
#define DEV_PMU_ONOFF2_CTL_ONOFF_OP_AND                         (0x0UL<<7)
#define DEV_PMU_ONOFF2_CTL_ONOFF_OP_OR                          (0x1UL<<7)
#define DEV_PMU_ONOFF2_CTL_ONOFF_OP_MASK                        (0x1UL<<7)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_32US                      (0x0UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_64US                      (0x1UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_128US                     (0x2UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_256US                     (0x3UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_512US                     (0x4UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_1024US                    (0x5UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_2048US                    (0x6UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_4096US                    (0x7UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_TIME_MASK                      (0x7UL<<4)
#define DEV_PMU_ONOFF2_CTL_ONOFF_EDGE_FALL                      (0x0UL<<2)
#define DEV_PMU_ONOFF2_CTL_ONOFF_EDGE_RISE                      (0x1UL<<2)
#define DEV_PMU_ONOFF2_CTL_ONOFF_EDGE_LOW                       (0x2UL<<2)
#define DEV_PMU_ONOFF2_CTL_ONOFF_EDGE_HIGH                      (0x3UL<<2)
#define DEV_PMU_ONOFF2_CTL_ONOFF_EDGE_MASK                      (0x3UL<<2)
#define DEV_PMU_ONOFF2_CTL_ONOFF_ON_OFF                         (0x0UL<<1)
#define DEV_PMU_ONOFF2_CTL_ONOFF_ON_ON                          (0x1UL<<1)
#define DEV_PMU_ONOFF2_CTL_ONOFF_ON_MASK                        (0x1UL<<1)
#define DEV_PMU_ONOFF2_CTL_ONOFF_RUN_DISABLE                    (0x0UL<<0)
#define DEV_PMU_ONOFF2_CTL_ONOFF_RUN_ENABLE                     (0x1UL<<0)
#define DEV_PMU_ONOFF2_CTL_ONOFF_RUN_MASK                       (0x1UL<<0)
/****PMU_ONOFF2_CTL end****/


/***********************************PMU_ONOFF2_SEL***********************************/
#define DEV_PMU_ONOFF2_SEL_GPIO_SEL_MASK                        (0xffffffUL<<0)
/****PMU_ONOFF2_SEL end****/


/***********************************PMU_ONOFF3_CTL***********************************/
#define DEV_PMU_ONOFF3_CTL_ONOFF_OP_AND                         (0x0UL<<7)
#define DEV_PMU_ONOFF3_CTL_ONOFF_OP_OR                          (0x1UL<<7)
#define DEV_PMU_ONOFF3_CTL_ONOFF_OP_MASK                        (0x1UL<<7)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_32US                      (0x0UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_64US                      (0x1UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_128US                     (0x2UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_256US                     (0x3UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_512US                     (0x4UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_1024US                    (0x5UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_2048US                    (0x6UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_4096US                    (0x7UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_TIME_MASK                      (0x7UL<<4)
#define DEV_PMU_ONOFF3_CTL_ONOFF_EDGE_FALL                      (0x0UL<<2)
#define DEV_PMU_ONOFF3_CTL_ONOFF_EDGE_RISE                      (0x1UL<<2)
#define DEV_PMU_ONOFF3_CTL_ONOFF_EDGE_LOW                       (0x2UL<<2)
#define DEV_PMU_ONOFF3_CTL_ONOFF_EDGE_HIGH                      (0x3UL<<2)
#define DEV_PMU_ONOFF3_CTL_ONOFF_EDGE_MASK                      (0x3UL<<2)
#define DEV_PMU_ONOFF3_CTL_ONOFF_ON_OFF                         (0x0UL<<1)
#define DEV_PMU_ONOFF3_CTL_ONOFF_ON_ON                          (0x1UL<<1)
#define DEV_PMU_ONOFF3_CTL_ONOFF_ON_MASK                        (0x1UL<<1)
#define DEV_PMU_ONOFF3_CTL_ONOFF_RUN_DISABLE                    (0x0UL<<0)
#define DEV_PMU_ONOFF3_CTL_ONOFF_RUN_ENABLE                     (0x1UL<<0)
#define DEV_PMU_ONOFF3_CTL_ONOFF_RUN_MASK                       (0x1UL<<0)
/****PMU_ONOFF3_CTL end****/


/***********************************PMU_ONOFF3_SEL***********************************/
#define DEV_PMU_ONOFF3_SEL_GPIO_SEL_MASK                        (0xffffffUL<<0)
/****PMU_ONOFF3_SEL end****/


/***********************************PMU_GPIO_LAT***********************************/
#define DEV_PMU_GPIO_LAT_MASK                                   (0xffffffUL<<0)
/****PMU_GPIO_LAT end****/


/***********************************PMU_GPIO_HLD***********************************/
#define DEV_PMU_GPIO_HLD_MASK                                   (0xffffffUL<<0)
/****PMU_GPIO_HLD end****/


/***********************************DEV_PMU register***********************************/
typedef struct{
    __IO    uint32_t    STATE_CTL;                               /* 0x0    PMU State Machine Control */
    __IO    uint32_t    PWR_CTL;                                 /* 0x4    PMU Power Control */
    __IO    uint32_t    VOLT_CTL;                                /* 0x8    PMU Voltage Control */
            uint32_t    RESERVED0;
    __IO    uint32_t    ALARM_CTL;                               /* 0x10    PMU Alarm Control */
    __IO    uint32_t    TRIM_CTL;                                /* 0x14    PMU Trim Control */
    __IO    uint32_t    LVD_CTL;                                 /* 0x18    PMU LVD Control */
    __IO    uint32_t    LVR_CTL;                                 /* 0x1c    PMU LVR Control */
    __IO    uint32_t    INT_EN;                                  /* 0x20    PMU Interrupt Control */
    __IO    uint32_t    WAK_EN;                                  /* 0x24    PMU Wakeup Control */
    __IO    uint32_t    PEND;                                    /* 0x28    PMU Pending */
    __I     uint32_t    STAT;                                    /* 0x2c    PMU Status */
    __IO    uint32_t    ONOFF0_CTL;                              /* 0x30    PMU ONOFF0 Control */
    __IO    uint32_t    ONOFF0_SEL;                              /* 0x34    PMU ONOFF0 Select */
    __IO    uint32_t    ONOFF1_CTL;                              /* 0x38    PMU ONOFF1 Control */
    __IO    uint32_t    ONOFF1_SEL;                              /* 0x3c    PMU ONOFF1 Select */
    __IO    uint32_t    ONOFF2_CTL;                              /* 0x40    PMU ONOFF2 Control */
    __IO    uint32_t    ONOFF2_SEL;                              /* 0x44    PMU ONOFF2 Select */
    __IO    uint32_t    ONOFF3_CTL;                              /* 0x48    PMU ONOFF3 Control */
    __IO    uint32_t    ONOFF3_SEL;                              /* 0x4c    PMU ONOFF3 Select */
    __IO    uint32_t    GPIO_LAT;                                /* 0x50    PMU Interrupt Control */
    __IO    uint32_t    GPIO_HLD;                                /* 0x54    PMU HOLD Control */
}DEV_PMU_RegDef;
/****DEV_PMU end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif

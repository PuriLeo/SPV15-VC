/**
* @file  		kss_ae_harmonic_enhancer.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2025-03-06 15:17
* @version     	V0.0
* @copyright    Copyright (c) 2017-2025  SpaceTouch Inc.
*/
#ifndef SRC_KSS_AE_HARMONIC_ENHANCER_H_
#define SRC_KSS_AE_HARMONIC_ENHANCER_H_

/**
* @brief
* @details		谐波增强
* @param		inpcm		输入音频地址
* 				outpcm		输出音频地址
* 				samples		处理音频点数
* 				enhancer	增强系数 q29 最大 2.0*(1L<<29)
* @return		0：成功
* 				other：失败
* @note			输入输出地址可以为同一地址
*/
int32_t kss_ae_harmonic_enhancer(int16_t * in, int16_t * out, int32_t size, int32_t drive);

#endif /* SRC_KSS_AE_HARMONIC_ENHANCER_H_ */

#ifndef _PX_DSP_H_
#define _PX_DSP_H_

#include <limits.h>
#include <stdint.h>

/* ====================================== Fast Math =================================================== */

uint32_t px_reciprocal_u32(uint32_t x, int32_t * exp);
uint64_t px_udivdds_approx(uint64_t di, uint32_t si);

uint32_t px_sqrt_u32(uint32_t x, int32_t * exp);
uint32_t px_invsqrt_u32(uint32_t x, int32_t * exp);

int32_t  px_logarithm_u64(uint64_t x, int32_t base_scale);

void	 px_biquad_iir_s16(int32_t len, int16_t *xn, int16_t *yn, int32_t *coefs, int32_t *states);
void	 px_cascade2x_biquad_iir_s16(int32_t len, int16_t *xn, int16_t *yn, int32_t *coefs, int32_t *states);

/* ==================================================================================================== */

typedef enum
{
	Backward_Transform = -1,
	Forward_Transform = 1
} transform_direction_t;

/* ====================================== FFTs ======================================================== */

typedef union
{
    uint64_t u64;
    int64_t s64;
    struct
    {
        uint32_t lo;
        uint32_t hi;
    } u32;
    struct
    {
        int32_t lo;
        int32_t hi;
    } s32;
    struct {
        int32_t real;
        int32_t imag;
    } c32;
} px64_t;

extern const px64_t twi_table256[];
extern const px64_t twi_table512[];
extern const px64_t twi_table1024[];

#define twi_table_rfft256	twi_table256
#define twi_table_cfft128	twi_table256

#define twi_table_rfft512	twi_table512
#define twi_table_cfft256	twi_table512

#define twi_table_rfft1024	twi_table1024
#define twi_table_cfft512	twi_table1024

void px_cfft (int32_t len, px64_t *in, px64_t *out, const px64_t *twi_table, int32_t direction);
void px_rfft (int32_t len, int32_t *in, px64_t *out, const px64_t *twi_table);
void px_rffti(int32_t len, px64_t *in, int32_t *out, const px64_t *twi_table);

/* ====================================== PRNG ======================================================== */

void srand(uint32_t seed);
int32_t rand(void);
/**
* @brief      	在从0开始的连续自然数中选择若干不重复的数字，按照从小到大的顺序排列
* @details
* @param[in]	range：自然数池大小，比如range=10表示从0-9的连续自然数池中选择。range不超过256。
* @param[in]	picks：需要选择的不重复数字的总数, 要求pick <= range。
* @param[in]	output：被选中的数字存放于output数组中，有效元素个数由picks决定。
* @return		none
* @note
*/
void random_samples	(int32_t range, int32_t picks, uint8_t * output);
/**
* @brief      	从元素池pool中随机抽取若干元素, 交换至元素池头部位置
* @details
* @param[in]	pool：元素池，元素为0-255的8bit无符号数，无初始顺序强制要求。
* @param[in]	size：元素池大小。
* @param[in]	picks：需要抽取的元素数目。
* @return		none
* @note			该函数执行后，元素池pool中起始n个元素为抽取结果。
*/
void random_shuffle	(uint8_t * pool, int32_t size, int32_t picks);

/* ======================================= NICE v1 Compatible Functions ================================ */

#endif /* _PX_DSP_H_ */

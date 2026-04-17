#ifndef __ATOMIC_H__
#define	__ATOMIC_H__

#include "kss.h"

typedef struct
{
	int32_t counter;
}atomic_t;

__STATIC_FORCEINLINE int32_t atomic_add_return(int32_t i, atomic_t *v)
{
	int32_t val;
	cpu_enter_critical();

	val = v->counter;
	val += i;
	v->counter = val;

	cpu_exit_critical();
	return val;
}


__STATIC_FORCEINLINE int32_t atomic_sub_return(int32_t i, atomic_t *v)
{
	int val;
	cpu_enter_critical();

	val = v->counter;
	val -= i;
	v->counter = val;

	cpu_exit_critical();
	return val;
}

__STATIC_FORCEINLINE void atomic_set(atomic_t *v, int32_t i)
{
	cpu_enter_critical();

	v->counter = i;

	cpu_exit_critical();
}


#define DEFINE_ATOMIC(x) \
    atomic_t x = {.counter = 0}

#define atomic_add(i, v)	atomic_add_return(i, v)
#define atomic_sub(i, v)	atomic_sub_return(i, v)

#define atomic_read(v)		((v)->counter)

#define atomic_inc(v)		atomic_add(1, v)
#define atomic_dec(v)		atomic_sub(1, v)

#define atomic_inc_and_test(v)		(atomic_add_return(1, v) == 0)
#define atomic_dec_and_test(v)		(atomic_sub_return(1, v) == 0)
#define atomic_inc_return(v)		(atomic_add_return(1, v))
#define atomic_dec_return(v)		(atomic_sub_return(1, v))
#define atomic_sub_and_test(i, v)	(atomic_sub_return(i, v) == 0)

#define atomic_add_negative(i,v)	(atomic_add_return(i, v) < 0)

#endif

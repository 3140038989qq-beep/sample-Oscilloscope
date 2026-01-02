#ifndef __wave_H__
#define __wave_H__

#include "math.h"
#include "main.h"


//∂®“Â
#define wave_size 100
#define pi 3.1415926535

typedef enum{
	wave_sin,
	wave_tri,
	wave_squ
}wave_TypeDef;



void wave_output(wave_TypeDef wave_type,uint32_t freq,float vol);
void squ_init(float vol);
void tri_init(float vol);
void sin_init(float vol);
#endif

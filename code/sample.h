#ifndef __sample_H__
#define __sample_H__


#include "main.h"
#include "adc.h"
#include "tim.h"

#define sample_size 100
extern uint16_t send_buf[sample_size];
extern uint16_t adc_buff[sample_size];
extern uint8_t sample_flag;
extern __IO uint8_t dam_carry_complete_flag;
void ADC_Start_Sampling(uint32_t sample_rate);
#endif

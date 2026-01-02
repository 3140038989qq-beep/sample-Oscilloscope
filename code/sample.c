#include "sample.h"



uint16_t adc_buff[sample_size];
uint16_t send_buf[sample_size];
uint8_t sample_flag=0;
__IO uint8_t dam_carry_complete_flag;//让编译器不要在寄存里读取，直接在内存里读取最新的


// 启动ADC+DMA+定时器采样
void ADC_Start_Sampling(uint32_t sample_rate) {
 
  uint32_t arr2 = (1000000 / sample_rate) - 1;
  __HAL_TIM_SET_AUTORELOAD(&htim3, arr2);
		


  // 启动DMA传输+ADC+定时器
  HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_buff, sample_size);
  HAL_TIM_Base_Start(&htim3);
}

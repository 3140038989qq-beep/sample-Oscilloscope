#include "wave.h"
#include "main.h"
#include "tim.h"
#include "dac.h"

uint16_t i;
__attribute__((aligned(4))) uint16_t sin_dot[wave_size];
__attribute__((aligned(4))) uint16_t tri_dot[wave_size];
__attribute__((aligned(4))) uint16_t squ_dot[wave_size];
uint32_t freq;
uint8_t wave_flag;
float vol;

// 正弦波初始化
void sin_init(float vol) {
    for (i = 0; i < wave_size; i++) {
        sin_dot[i] = 2048 + ((2047 * vol) / 3.3) * sin(2 * pi * i / wave_size);
    }
		wave_flag=1;
}

// 三角波初始化
void tri_init(float vol) {
    uint16_t step = (4095 * (vol/ 3.3)) / (wave_size / 2);
    for (i = 0; i < wave_size / 2; i++) {  // 上升段
        tri_dot[i] = i * step;
    }
    for (i = wave_size / 2; i < wave_size; i++) {  // 下降段
        tri_dot[i] = (4095 * (vol / 3.3)) - (i - wave_size / 2) * step;
    }
		wave_flag=2;
}

// 方波初始化
void squ_init(float vol) {
    uint16_t high_level = (4095 * (vol / 3.3));
    for (i = 0; i < wave_size / 2; i++) {  // 高电平
        squ_dot[i] = high_level;
    }
    for (i = wave_size / 2; i < wave_size; i++) {  // 低电平
        squ_dot[i] = 0;
    }
		wave_flag=3;
}



void wave_output(wave_TypeDef wave_type,uint32_t freq,float vol)//输出波形的函数
	{
		switch(wave_type)
		{
			case wave_sin:
				sin_init( vol);
			  break;
			case wave_tri:
				tri_init(vol);
			  break;
			case wave_squ:
				squ_init(vol);
			  break;
		}
		 // 停止定时器和DAC（避免切换时冲突）
    HAL_TIM_Base_Stop(&htim6);
    HAL_DAC_Stop_DMA(&hdac, DAC_CHANNEL_1);

    //  计算定时器ARR值（修正运算顺序，避免溢出）
    uint32_t arr1 = (1000000 / (freq * wave_size)) - 1;
    __HAL_TIM_SET_AUTORELOAD(&htim6, arr1);
    __HAL_TIM_SET_COUNTER(&htim6, 0);  // 重置计数器
		
		switch(wave_type)
		{
			case wave_sin:
				HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t*)sin_dot, wave_size, DAC_ALIGN_12B_R);
        break;
			case wave_tri:
				HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t*)tri_dot, wave_size, DAC_ALIGN_12B_R);
			  break;
			case wave_squ:
				HAL_DAC_Start_DMA(&hdac, DAC_CHANNEL_1, (uint32_t*)squ_dot, wave_size, DAC_ALIGN_12B_R);
			  break;
			
		}
		 HAL_TIM_Base_Start(&htim6);
  }


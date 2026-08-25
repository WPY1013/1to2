#include "temp_detec.h"
#include "main.h"
#include "string.h"
#include "adc.h"


uint8_t CC1_flag = 0;
uint8_t Seat_CC2_flag = 0;
#define AVG_CNT 10
// ===================== ADC1 滑动缓存 =====================
static float buf_t1[AVG_CNT] = {0};
static float buf_t2[AVG_CNT] = {0};
static float buf_s3t1[AVG_CNT] = {0};
static float buf_s2cc2[AVG_CNT] = {0};
static uint8_t idx_t1 = 0, idx_t2 = 0, idx_s3t1 = 0, idx_s2cc2 = 0;

// ===================== ADC2 滑动缓存 =====================
static float buf_s1t1[AVG_CNT] = {0};
static float buf_s1t2[AVG_CNT] = {0};
static float buf_s2t1[AVG_CNT] = {0};
static float buf_s2t2[AVG_CNT] = {0};
static float buf_s3t2[AVG_CNT] = {0};
static float buf_wcc1[AVG_CNT] = {0};
static float buf_s1cc2[AVG_CNT] = {0};
static uint8_t idx_s1t1=0, idx_s1t2=0, idx_s2t1=0, idx_s2t2=0, idx_s3t2=0, idx_wcc1=0, idx_s1cc2=0;

// ===================== ADC3 滑动缓存 =====================
static float buf_s4t1[AVG_CNT] = {0};
static float buf_s4t2[AVG_CNT] = {0};
static float buf_s3cc2[AVG_CNT] = {0};
static float buf_s4cc2[AVG_CNT] = {0};
static uint8_t idx_s4t1=0, idx_s4t2=0, idx_s3cc2=0, idx_s4cc2=0;

// 全局变量定义不变
extern uint16_t adc1_buffer[ADC1_BUFFER_SIZE];
extern uint16_t adc2_buffer[ADC2_BUFFER_SIZE];
extern uint16_t adc3_buffer[ADC3_BUFFER_SIZE];
uint16_t Wire_T1_value = 0;
uint16_t Wire_T2_value = 0;
uint16_t Seat3_T1_value = 0;
uint16_t Seat2_CC2_value = 0;
float Wire_T1_V = 0;
float Wire_T1_R = 0;
float Wire_T2_V = 0;
float Wire_T2_R = 0;
float Seat3_T1_V = 0;
float Seat3_T1_R = 0;
float Seat2_CC2_V = 0;

uint16_t Seat1_T1_value = 0;
uint16_t Seat1_T2_value = 0;
float Seat1_T1_V = 0;
float Seat1_T1_R = 0;
float Seat1_T2_V = 0;
float Seat1_T2_R = 0;

uint16_t Seat2_T1_value = 0;
uint16_t Seat2_T2_value = 0;
float Seat2_T1_V = 0;
float Seat2_T1_R = 0;
float Seat2_T2_V = 0;
float Seat2_T2_R = 0;

uint16_t Wire_CC1_value = 0;
float Wire_CC1_V = 0;
uint16_t Seat1_CC2_value = 0;
float Seat1_CC2_V = 0;

uint16_t Seat3_T2_value = 0;
float Seat3_T2_V = 0;
float Seat3_T2_R = 0;

uint16_t Seat4_T1_value = 0;
uint16_t Seat4_T2_value = 0;
float Seat4_T1_V = 0;
float Seat4_T1_R = 0;
float Seat4_T2_V = 0;
float Seat4_T2_R = 0;

uint16_t Seat3_CC2_value = 0;
float Seat3_CC2_V = 0;
uint16_t Seat4_CC2_value = 0;
float Seat4_CC2_V = 0;

void Temp_ADC1(void)
{
		if(ADC1_flag){
				ADC1_flag = 0;
				float single_v;
				float sum;
				uint8_t i;
				
				//U1-22 PA2 枪线T1
				Wire_T1_value = adc1_buffer[0];
				single_v = 3.3f * (float)Wire_T1_value / 4095.0f;
				buf_t1[idx_t1] = single_v;
				idx_t1 = (idx_t1 + 1) % AVG_CNT;
				sum = 0.0f;
				for(i = 0; i < AVG_CNT; i++) sum += buf_t1[i];
				Wire_T1_V = sum / AVG_CNT;
				Wire_T1_R = (112.4083f * Wire_T1_V + 897.449f) / (983.1485f - 56.5958f * Wire_T1_V);

				//U1-25 PA3 枪线T2
				Wire_T2_value = adc1_buffer[1];
				single_v = 3.3f * (float)Wire_T2_value / 4095.0f;
				buf_t2[idx_t2] = single_v;
				idx_t2 = (idx_t2 + 1) % AVG_CNT;
				sum = 0.0f;
				for(i = 0; i < AVG_CNT; i++) sum += buf_t2[i];
				Wire_T2_V = sum / AVG_CNT;
				Wire_T2_R =(112.4083f * Wire_T2_V + 897.449f) / (983.1485f - 56.5958f * Wire_T2_V);

				//U1-33 PB1 枪座3T1
				Seat3_T1_value = adc1_buffer[2];
				single_v = 3.3f * (float)Seat3_T1_value / 4095.0f;
				buf_s3t1[idx_s3t1] = single_v;
				idx_s3t1 = (idx_s3t1 + 1) % AVG_CNT;
				sum = 0.0f;
				for(i = 0; i < AVG_CNT; i++) sum += buf_s3t1[i];
				Seat3_T1_V = sum / AVG_CNT;
				Seat3_T1_R = (112.4083f * Seat3_T1_V + 897.449f) / (983.1485f - 56.5958f * Seat3_T1_V);

				//U1-32 PB0 枪座2CC2
				Seat2_CC2_value = adc1_buffer[3];
				single_v = 3.3f * (float)Seat2_CC2_value / 4095.0f;
				buf_s2cc2[idx_s2cc2] = single_v;
				idx_s2cc2 = (idx_s2cc2 + 1) % AVG_CNT;
				sum = 0.0f;
				for(i = 0; i < AVG_CNT; i++) sum += buf_s2cc2[i];
				Seat2_CC2_V = sum / AVG_CNT;
			}
}

// ===================== 新增 Temp_ADC2 函数 =====================
void Temp_ADC2(void)
{
	if(ADC2_flag)
	{
		ADC2_flag = 0;
		float single_v;
		float sum;
		uint8_t i;

		//U1-26 PA4 枪座1T1
		Seat1_T1_value = adc2_buffer[0];
		single_v = 3.3f * (float)Seat1_T1_value / 4095.0f;
		buf_s1t1[idx_s1t1] = single_v;
		idx_s1t1 = (idx_s1t1 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s1t1[i];
		Seat1_T1_V = sum / AVG_CNT;
		Seat1_T1_R = (112.4083f * Seat1_T1_V + 897.449f) / (983.1485f - 56.5958f * Seat1_T1_V);

		//U1-27 PA5 枪座1T2
		Seat1_T2_value = adc2_buffer[1];
		single_v = 3.3f * (float)Seat1_T2_value / 4095.0f;
		buf_s1t2[idx_s1t2] = single_v;
		idx_s1t2 = (idx_s1t2 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s1t2[i];
		Seat1_T2_V = sum / AVG_CNT;
		Seat1_T2_R = (112.4083f * Seat1_T2_V + 897.449f) / (983.1485f - 56.5958f * Seat1_T2_V);

		//U1-28 PA6 枪座2T1
		Seat2_T1_value = adc2_buffer[2];
		single_v = 3.3f * (float)Seat2_T1_value / 4095.0f;
		buf_s2t1[idx_s2t1] = single_v;
		idx_s2t1 = (idx_s2t1 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s2t1[i];
		Seat2_T1_V = sum / AVG_CNT;
		Seat2_T1_R = (112.4083f * Seat2_T1_V + 897.449f) / (983.1485f - 56.5958f * Seat2_T1_V);

		//U1-29 PA7 枪座2T2
		Seat2_T2_value = adc2_buffer[3];
		single_v = 3.3f * (float)Seat2_T2_value / 4095.0f;
		buf_s2t2[idx_s2t2] = single_v;
		idx_s2t2 = (idx_s2t2 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s2t2[i];
		Seat2_T2_V = sum / AVG_CNT;
		Seat2_T2_R = (112.4083f * Seat2_T2_V + 897.449f) / (983.1485f - 56.5958f * Seat2_T2_V);

		//U1-34 PB2 枪座3T2
		Seat3_T2_value = adc2_buffer[6];
		single_v = 3.3f * (float)Seat3_T2_value / 4095.0f;
		buf_s3t2[idx_s3t2] = single_v;
		idx_s3t2 = (idx_s3t2 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s3t2[i];
		Seat3_T2_V = sum / AVG_CNT;
		Seat3_T2_R = (112.4083f * Seat3_T2_V + 897.449f) / (983.1485f - 56.5958f * Seat3_T2_V);

		//U1-30 PC4 枪线CC1（CC通道仅存原始值，不计算电阻）
		Wire_CC1_value = adc2_buffer[4];
		single_v = 3.3f * (float)Wire_CC1_value / 4095.0f;
		buf_wcc1[idx_wcc1] = single_v;
		idx_wcc1 = (idx_wcc1 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_wcc1[i];
		Wire_CC1_V = sum / AVG_CNT;
		if(Wire_CC1_V < 2.4f){CC1_flag = 1;}
		if(Wire_CC1_V > 3.0f){CC1_flag = 0;}
		//U1-31 PC5 枪座1CC2（CC通道仅存原始值，不计算电阻）
		Seat1_CC2_value = adc2_buffer[5];
		single_v = 3.3f * (float)Seat1_CC2_value / 4095.0f;
		buf_s1cc2[idx_s1cc2] = single_v;
		idx_s1cc2 = (idx_s1cc2 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s1cc2[i];
		Seat1_CC2_V = sum / AVG_CNT;
		if(Seat1_CC2_V < 2.4f){Seat_CC2_flag = 1;}
		if(Seat1_CC2_V >3.0f){Seat_CC2_flag = 0;}
	}
}

// ===================== 新增 Temp_ADC3 函数 =====================
void Temp_ADC3(void)
{
	if(ADC3_flag)
	{
		ADC3_flag = 0;
		float single_v;
		float sum;
		uint8_t i;

		//U1-39 PE8 枪座4T1
		Seat4_T1_value = adc3_buffer[0]; // 修复原代码写错的 adc1_buffer → adc3_buffer
		single_v = 3.3f * (float)Seat4_T1_value / 4095.0f;
		buf_s4t1[idx_s4t1] = single_v;
		idx_s4t1 = (idx_s4t1 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s4t1[i];
		Seat4_T1_V = sum / AVG_CNT;
		Seat4_T1_R = (112.4083f * Seat4_T1_V + 897.449f) / (983.1485f - 56.5958f * Seat4_T1_V);

		//U1-40 PE9 枪座4T2
		Seat4_T2_value = adc3_buffer[1];
		single_v = 3.3f * (float)Seat4_T2_value / 4095.0f;
		buf_s4t2[idx_s4t2] = single_v;
		idx_s4t2 = (idx_s4t2 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s4t2[i];
		Seat4_T2_V = sum / AVG_CNT;
		Seat4_T2_R = (112.4083f * Seat4_T2_V + 897.449f) / (983.1485f - 56.5958f * Seat4_T2_V);

		//U1-41 PE10 枪座3CC2
		Seat3_CC2_value = adc3_buffer[2];
		single_v = 3.3f * (float)Seat3_CC2_value / 4095.0f;
		buf_s3cc2[idx_s3cc2] = single_v;
		idx_s3cc2 = (idx_s3cc2 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s3cc2[i];
		Seat3_CC2_V = sum / AVG_CNT;

		//U1-42 PE11 枪座4CC2
		Seat4_CC2_value = adc3_buffer[3];
		single_v = 3.3f * (float)Seat4_CC2_value / 4095.0f;
		buf_s4cc2[idx_s4cc2] = single_v;
		idx_s4cc2 = (idx_s4cc2 + 1) % AVG_CNT;
		sum = 0.0f;
		for(i = 0; i < AVG_CNT; i++) sum += buf_s4cc2[i];
		Seat4_CC2_V = sum / AVG_CNT;
	}
}

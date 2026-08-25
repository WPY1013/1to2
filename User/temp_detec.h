#ifndef __TEMP_DETEC_H
#define __TEMP_DETEC_H
#include "stdint.h"

extern float Wire_T1_V;
extern float Wire_T1_R;
extern float Wire_T2_V;
extern float Wire_T2_R;
extern float Seat3_T1_V;
extern float Seat3_T1_R;
extern float Seat2_CC2_V;

extern float Seat1_T1_V;
extern float Seat1_T1_R;
extern float Seat1_T2_V;
extern float Seat1_T2_R;
extern float Seat2_T1_V;
extern float Seat2_T1_R;
extern float Seat2_T2_V;
extern float Seat2_T2_R;
extern float Seat3_T2_V;
extern float Seat3_T2_R;

extern float Seat4_T1_V;
extern float Seat4_T1_R;
extern float Seat4_T2_V;
extern float Seat4_T2_R;
extern float Seat3_CC2_V;
extern float Seat4_CC2_V;

void Temp_ADC1(void);
void Temp_ADC2(void);
void Temp_ADC3(void);

#endif

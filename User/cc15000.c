/**
		CAN3 		-->		枪线  	--> 	FDCAN2
		CAN1 		-->		枪座1 	--> 	FDCAN1
		CAN2 		-->		枪座2 	--> 	FDCAN3
		CAN4 		--> 	枪座3 	--> 	SPI3
		CAN5 		--> 	枪座4 	--> 	SPI2
*/
#include "cc15000.h"
#include "temp_detec.h"
#include "cc_detec.h"
#include "tim.h"
#include "fdcan.h"
#include "mcp2515t.h"
volatile uint8_t Upele_MASK = 0x00;

void Seat1_frame1(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
		CAN2_SendFrame3_Fixed();                     
}
void Seat2_frame1(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
		CAN3_SendFrame3_Fixed();                     
}
void Seat3_frame1(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
		CAN4_SendFrame3_Fixed();                     
}
void Seat4_frame1(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
		CAN5_SendFrame3_Fixed();                     
}
void Seat1_frame2(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
	 uint8_t data_frame = data[0];  
   if(data_frame == 0x00) CAN2_SendFrame4_UnDischarge();                       
	 if(data_frame == 0x05) 
		{
			if(!CC_MASK)//枪线枪座均未插入
			{
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_NO_GUN_CONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}else if(!(CC_MASK&CC1_MASK)){//枪线未插入
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_GUN_LINE_DISCONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}else if(!(CC_MASK&~CC1_MASK)){//枪座未插入
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_GUN_BASE_DISCONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}
			//判断有无其他枪座充电
			if(Upele_MASK == 0)
			{
				CAN_SendBCU_DisCharge(1);//没有其他枪座充电，上电
				Time_NonBlock_Stop();//停止计时
				Clear_StateErrCode();//清除故障码
			}
			//将对应位置1告诉其他枪座该枪座正在充电
			Upele_MASK |= Upele1_MASK;

			CAN2_SendFrame5_Discharging();
		}
	 if(data_frame == 0x56) 
		{
			CAN2_SendFrame4_UnDischarge();
			//判断有无其他枪座充电
			if((Upele_MASK & ~Upele1_MASK) == 0)
			{
				//没有其他枪座充电，下电
				CAN_SendBCU_DisCharge(2);
			}
			////将对应位清0告诉其他枪座该枪座没有充电
			Upele_MASK &= ~Upele1_MASK;

		}
}
void Seat2_frame2(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
	 uint8_t data_frame = data[0];  
   if(data_frame == 0x00) CAN3_SendFrame4_UnDischarge();                       
	 if(data_frame == 0x05) 
		{
			if(!CC_MASK)//枪线枪座均未插入
			{
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_NO_GUN_CONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}else if(!(CC_MASK&CC1_MASK)){//枪线未插入
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_GUN_LINE_DISCONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}else if(!(CC_MASK&~CC1_MASK)){//枪座未插入
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_GUN_BASE_DISCONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}
			//判断有无其他枪座充电
			if(Upele_MASK == 0)
			{
				CAN_SendBCU_DisCharge(1);//没有其他枪座充电，上电
				Time_NonBlock_Stop();//停止计时
				Clear_StateErrCode();//清除故障码
			}
			//将对应位置1告诉其他枪座该枪座正在充电
			Upele_MASK |= Upele2_MASK;
			CAN3_SendFrame5_Discharging();
		}
	 if(data_frame == 0x56) 
		{
			CAN3_SendFrame4_UnDischarge();
			//判断有无其他枪座充电
			if((Upele_MASK & ~Upele2_MASK)== 0)
			{
				//没有其他枪座充电，下电
				CAN_SendBCU_DisCharge(2);
			}
			////将对应位清0告诉其他枪座该枪座没有充电
			Upele_MASK &= ~Upele2_MASK;
		}
}
void Seat3_frame2(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
	 uint8_t data_frame = data[0];  
   if(data_frame == 0x00) CAN4_SendFrame4_UnDischarge();                       
	 if(data_frame == 0x05) 
		{
			if(!CC_MASK)//枪线枪座均未插入
			{
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_NO_GUN_CONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}else if(!(CC_MASK&CC1_MASK)){//枪线未插入
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_GUN_LINE_DISCONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}else if(!(CC_MASK&~CC1_MASK)){//枪座未插入
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_GUN_BASE_DISCONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}
			//判断有无其他枪座充电
			if(Upele_MASK == 0)
			{
				CAN_SendBCU_DisCharge(1);//没有其他枪座充电，上电
				Time_NonBlock_Stop();//停止计时
				Clear_StateErrCode();//清除故障码
			}
			//将对应位置1告诉其他枪座该枪座正在充电
			Upele_MASK |= Upele3_MASK;
			CAN4_SendFrame5_Discharging();
		}
	 if(data_frame == 0x56) 
		{
			CAN4_SendFrame4_UnDischarge();
			//判断有无其他枪座充电
			if((Upele_MASK & ~Upele3_MASK)== 0)
			{
				//没有其他枪座充电，下电
				CAN_SendBCU_DisCharge(2);
			}
			//将对应位清0告诉其他枪座该枪座没有充电
			Upele_MASK &= ~Upele3_MASK;
		}
}
void Seat4_frame2(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
	 uint8_t data_frame = data[0];  
   if(data_frame == 0x00) CAN5_SendFrame4_UnDischarge();                       
	 if(data_frame == 0x05) 
		{
			if(!CC_MASK)//枪线枪座均未插入
			{
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_NO_GUN_CONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}else if(!(CC_MASK&CC1_MASK)){//枪线未插入
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_GUN_LINE_DISCONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}else if(!(CC_MASK&~CC1_MASK)){//枪座未插入
				Set_State(STATE_DEFAULT);
				Set_StateErrCode(ERR_GUN_BASE_DISCONNECT);//更新故障码
				if(Upele_MASK != 0){
					CAN_SendBCU_DisCharge(2);
					Upele_MASK = 0;
				}
				return ;
			}
			//判断有无其他枪座充电
			if(Upele_MASK == 0)
			{
				CAN_SendBCU_DisCharge(1);//没有其他枪座充电，上电
				Time_NonBlock_Stop();//停止计时
				Clear_StateErrCode();//清除故障码
			}
			//将对应位置1告诉其他枪座该枪座正在充电
			Upele_MASK |= Upele4_MASK;
			CAN5_SendFrame5_Discharging();
		}
	 if(data_frame == 0x56) 
		{
			CAN5_SendFrame4_UnDischarge();
			//判断有无其他枪座充电
			if((Upele_MASK & ~Upele4_MASK)== 0)
			{
				//没有其他枪座充电，下电
				CAN_SendBCU_DisCharge(2);
			}
			////将对应位清0告诉其他枪座该枪座没有充电
			Upele_MASK &= ~Upele4_MASK;
		}
}
// ===================== 接收函数 =====================

void Seat1_CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len) {
	if (len != 8) return;
	uint32_t base_id = can_id & 0xFFFFFFFF;
	switch (base_id) {
		case 0x1800F457: Seat1_frame1(data, len); break;
		case 0x1801F457: Seat1_frame2(data, len); break;
		default:
			break;
	}
}
void Seat2_CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len) {
	if (len != 8) return;
	uint32_t base_id = can_id & 0xFFFFFFFF;
	switch (base_id) {
		case 0x1800F457: Seat2_frame1(data, len); break;
		case 0x1801F457: Seat2_frame2(data, len); break;
		default:
			break;
	}
}
void Seat3_CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len) {
	if (len != 8) return;
	uint32_t base_id = can_id & 0xFFFFFFFF;
	switch (base_id) {
		case 0x1800F457: Seat3_frame1(data, len); break;
		case 0x1801F457: Seat3_frame2(data, len); break;
		default:
			break;
	}
}
void Seat4_CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len) {
	if (len != 8) return;
	uint32_t base_id = can_id & 0xFFFFFFFF;
	switch (base_id) {
		case 0x1800F457: Seat4_frame1(data, len); break;
		case 0x1801F457: Seat4_frame2(data, len); break;
		default:
			break;
	}
}



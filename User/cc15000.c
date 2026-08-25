#include "cc15000.h"
uint8_t CHARGEING = 0;
void frame1(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
		CAN_SendFrame3_Fixed();                     
}
void frame2(const uint8_t* data , uint8_t len) {
	
	if(len != 8){// 检查数据长度
		return;
	}
	 uint8_t data_frame = data[0];  
   if(data_frame == 0x00) CAN_SendFrame4_UnDischarge();                       
	 if(data_frame == 0x05) {
			 if(CHARGEING == 0){
					CAN_SendBCU_DisCharge(1);
					CHARGEING = 1;
			 }
			CAN_SendFrame5_Discharging();
	 }
	 if(data_frame == 0x56) {
		 CAN_SendFrame4_UnDischarge();
		 if(CHARGEING == 1){
			 CAN_SendBCU_DisCharge(2);
			 CHARGEING = 0;
		 }
	 }
}
// ===================== 接收函数 =====================

void CC15000_CAN_Receive(uint32_t can_id, const uint8_t* data, uint8_t len) {
	if (len != 8) return;
	uint32_t base_id = can_id & 0xFFFFFFFF;
	switch (base_id) {
		case 0x1800F457: frame1(data, len); break;
		case 0x1801F457: frame2(data, len); break;
		default:
			break;
	}
}

// ===================== 初始化函数 =====================
void CC15000_Data_Init(void) {

}

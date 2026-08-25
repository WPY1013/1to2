#include "myspi.h"

void SPI2_CS(uint8_t bit)
{
		HAL_GPIO_WritePin(SPI2_CS2_PORT, SPI2_CS2_PIN, (GPIO_PinState)bit);
}

void SPI2_CLK(uint8_t bit)
{
		HAL_GPIO_WritePin(SPI2_SCK_PORT, SPI2_SCK_PIN, (GPIO_PinState)bit);
}

void SPI2_MOSI_Write(uint8_t bit)
{
		HAL_GPIO_WritePin(SPI2_MOSI_PORT, SPI2_MOSI_PIN, (GPIO_PinState)bit);
}
uint8_t SPI2_MISO_Receive(void)
{
	return HAL_GPIO_ReadPin(SPI2_MISO_PORT,SPI2_MISO_PIN);
}

void Myspi2_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct = {0};
		__HAL_RCC_GPIOB_CLK_ENABLE();
		__HAL_RCC_GPIOF_CLK_ENABLE();
		
		GPIO_InitStruct.Pin = SPI2_SCK_PIN|SPI2_CS2_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);
		GPIO_InitStruct.Pin = SPI2_MOSI_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = SPI2_MISO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
		
		SPI2_CS(1);
		SPI2_CLK(0);
}

void SPI3_CS(uint8_t bit)
{
		HAL_GPIO_WritePin(SPI3_CS3_PORT, SPI3_CS3_PIN, (GPIO_PinState)bit);
}

void SPI3_CLK(uint8_t bit)
{
		HAL_GPIO_WritePin(SPI3_SCK_PORT, SPI3_SCK_PIN, (GPIO_PinState)bit);
}

void SPI3_MOSI_Write(uint8_t bit)
{
		HAL_GPIO_WritePin(SPI3_MOSI_PORT, SPI3_MOSI_PIN, (GPIO_PinState)bit);
}
uint8_t SPI3_MISO_Receive(void)
{
	return HAL_GPIO_ReadPin(SPI3_MISO_PORT,SPI3_MISO_PIN);
}

void Myspi3_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct = {0};
		__HAL_RCC_GPIOC_CLK_ENABLE();
		__HAL_RCC_GPIOA_CLK_ENABLE();
		
		GPIO_InitStruct.Pin = SPI3_SCK_PIN|SPI3_MOSI_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
		GPIO_InitStruct.Pin = SPI3_CS3_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
		
		GPIO_InitStruct.Pin = SPI3_MISO_PIN;
		GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
		GPIO_InitStruct.Pull = GPIO_PULLUP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
		
		SPI3_CS(1);
		SPI3_CLK(0);
}


void Myspi2_Start(void){SPI2_CS(0);}
void Myspi2_End(void){SPI2_CS(1);}
//模式0
uint8_t Myspi2_SwapByte(uint8_t Byte)
{
		for(uint8_t i = 0; i < 8; i++)
		{
			SPI2_MOSI_Write(Byte & 0x80);
			Byte <<= 1;
			SPI2_CLK(1);
			if(SPI2_MISO_Receive() == 1){Byte |= 0x01;}
			SPI2_CLK(0);
		}
		
		return Byte;
}
void Myspi3_Start(void){SPI3_CS(0);}
void Myspi3_End(void){SPI3_CS(1);}
//模式0
uint8_t Myspi3_SwapByte(uint8_t Byte)
{
		for(uint8_t i = 0; i < 8; i++)
		{
			SPI3_MOSI_Write(Byte & 0x80);
			Byte <<= 1;
			SPI3_CLK(1);
			if(SPI3_MISO_Receive() == 1){Byte |= 0x01;}
			SPI3_CLK(0);
		}
		
		return Byte;
}

#include "stm32f4xx.h"
volatile unsigned int adc_data =0;
int main(void){
	//ADC Modules -ADC1
	//choose the ADC channel -PA0
	//internal oscillator for system clock of stm32F4 (16 MHZ)
	RCC->CR |= (1<<0);
	//ADC CHANNEL port clock enabled (GPIOA)
	RCC->AHB1ENR |= (1<<0);
	//analog function select for analog pin
	GPIOA->MODER |=(1<<2)|(1<<3);
	//enable clock for ADC1 
	RCC->APB2ENR |= (1<<8);
	//ADC1 off
	ADC1->CR2 &= (~(1<<0));
	//conversion sequence start
	ADC1->SQR3 |= (1<<5);
	//setting no of conversions to be 1 (1 single channel)
	ADC1->SQR1 =0x0000;
	//ADC1 on
	ADC1->CR2 |= (1<<0);
	//continiuos conversion mode
	ADC1->CR2 |= (1<<1);
	//start adc convertion
	ADC1->CR2 |=1<<30;

	while(1)
	{
	//wait for the conversion to complete
		while (!( ADC1 ->SR & (1<<1) )){}
	//read converted result
		adc_data = ADC1->DR;
	}
}
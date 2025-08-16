
/* common cathod 7seg display
a : pa10
b:pb3
c:pb5
d:pb4
e:pb10
f:pa8
g:pa9
dp:pc7
----> gpioa,gpiob,gpioc
*/

#include <stdio.h>
#include "stm32f4xx.h"

void delay(long d){
	while(d--);
}

void PrintData(unsigned char data){ //8bit hex data ex : 00000000 or 0x0000  
	
	if((data & 0x01)  == 0x01){GPIOA->ODR |=  (1<<10 );} // bit 0 : a -> pa10
	else{GPIOA->ODR &= (~(1<<10));}
	
	if((data & 0x02) == 0x02) {GPIOB->ODR |=  (1<<3 );} //	 bit 1 : b -> pb3
	else                      {GPIOB->ODR &=  ~(1<<3 );}
	
	if((data & 0x04) == 0x04) {GPIOB->ODR |=  (1<<5 );} //	 bit 2 : c -> pb5
	else                      {GPIOB->ODR &=  (~(1<<5 ));}
		
	if((data & 0x08) == 0x08) {GPIOB->ODR |=  (1<<4 );} //	 bit 3 : d -> pb4
	else                      {GPIOB->ODR &=  (~(1<<4 ));}
	
	if((data & 0x10) == 0x10) {GPIOB->ODR |=  (1<<10 );} //	 bit 4 : e -> pb10
	else                      {GPIOB->ODR &=  (~(1<<10 ));}
	
	if((data & 0x20) == 0x20) {GPIOA->ODR |=  (1<<8 );} //	 bit 5 : f -> pa8
	else                      {GPIOA->ODR &=  (~(1<<10 ));}
	
	if((data & 0x40) == 0x40) {GPIOA->ODR |=  (1<<9 );} //	 bit 6 : g -> pa9
	else                      {GPIOA->ODR &=  (~(1<<9 ));}
	
	if((data & 0x80) == 0x80 ) {GPIOC->ODR |=  (1<<7 );} //	 bit 7 : db -> pc7
	else                      {GPIOC->ODR &=  (~(1<<7 ));}
}



int main(void){
	
	RCC->CR = RCC->CR | (1<<0);  // enabling the sys clock
	RCC->AHB1ENR = RCC->AHB1ENR | (1<<0) | (1<<1) | (1<<2); //enabling the clock for gpioa gpiob gpioc
	
  GPIOA -> MODER = GPIOA->MODER | (1<<20) | (1<<16) | (1<<18); //PA10 ,PA9, PA8 output
	GPIOB -> MODER = GPIOB->MODER | (1<<6) | (1<<8) | (1<<10) | (1<<20); //PB3 ,PB4 ,PB5 ,PB10 output
  GPIOC -> MODER = GPIOC->MODER | (1<<14);  //PC7 output

	while(1){
		//common cathode   
		// 0x3f , 0x06 , 0x5b , 0x4f , 0x66 , 0x6d , 0x7c , 0x07 , 0x7f , 0x6f 
		
		PrintData(0x3f);  //0
		delay(1000000);
		PrintData(0x06);  //1
		delay(1000000);
		PrintData(0x5b);  //2
		delay(1000000);
		PrintData(0x4f);  //3
		delay(1000000);
		PrintData(0x66);  //4
		delay(1000000);
		PrintData(0x6d);  //5
		delay(1000000);
		PrintData(0x7c);  //6
		delay(1000000);
		PrintData(0x07);  //7
		delay(1000000);
		PrintData(0x7f);  //8
		delay(1000000);
		PrintData(0x6f);  //9
		delay(1000000);
	}
}
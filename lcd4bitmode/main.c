/*
All configured as OUTPUTS
d4 : PB10
d5 : PA8
d6 : PA9
d7 : PC7

en : PA6
rw : PA7
rs : PB6
GPIOA , GPIOB , GPIOC
*/ 
#include <stdio.h>
#include "stm32f4xx.h"

void delay(long d){
	while(d--);
}

void PrintData(unsigned char data){ //8bit hex data ex : 00000000 or 0x0000  

	if((data & 0x10) == 0x10)  {GPIOB->ODR |=  (1<<10 );} //	 bit 4 : d4 -> pb10
	else                       {GPIOB->ODR &=  (~(1<<10 ));}
	
	if((data & 0x20) == 0x20)  {GPIOA->ODR |=  (1<<8 );} //	 bit 5 : d5 -> pa8
	else                       {GPIOA->ODR &=  (~(1<<10 ));}
	
	if((data & 0x40) == 0x40)  {GPIOA->ODR |=  (1<<9 );} //	 bit 6 : d6 -> pa9
	else                       {GPIOA->ODR &=  (~(1<<9 ));}
	
	if((data & 0x80) == 0x80 ) {GPIOC->ODR |=  (1<<7 );} //	 bit 7 : d7 -> pc7
	else                       {GPIOC->ODR &=  (~(1<<7 ));}
}

void lcd_data(unsigned char data){  // function n1 :passing data to data register of lcd for printing data to lcd
	PrintData(data);                  // 0 pass the 8bit data to data lines of lcd
	GPIOA->ODR &=(~(1<<7));           //1 RW line be low
	GPIOB->ODR |= (1<<6);             //2 RS line of lcd High
	GPIOA->ODR |=(1<<6);              //3 EN Line of lcd be high  : clock of LCD
	delay(1000000);                   //delay
	GPIOA->ODR &= (~(1<<6));          //drive EN line of lcd be LOW 
	
	PrintData(data<<4);               // 0 pass the 8bit data to data lines of lcd
	GPIOA->ODR &=(~(1<<7));           //1 RW line be low
	GPIOB->ODR |= (1<<6);             //2 RS line of lcd High
	GPIOA->ODR |=(1<<6);              //3 EN Line of lcd be high  : clock of LCD
	delay(1000000);                   //delay
	GPIOA->ODR &= (~(1<<6));          //drive EN line of lcd be LOW 
}



void lcd_Command(unsigned char command){  // function n2 :passing commands to lcd exmp: move cursor
	
  PrintData(command);                // 0 pass the 8bit data to data lines of lcd
	GPIOA->ODR &=(~(1<<7));           //1 RW line be low
	GPIOB->ODR &= (~(1<<6));          //2 RS line of lcd Low
	GPIOA->ODR |=(1<<6);              //3 EN Line of lcd be high  : clock of LCD
	delay(1000000);                   //delay
	GPIOA->ODR &= (~(1<<6));          //drive EN line of lcd be LOW 
	
	PrintData(command<<4);             // 0 pass the 8bit data to data lines of lcd
	GPIOA->ODR &=(~(1<<7));           //1 RW line be low
	GPIOB->ODR &= (~(1<<6));          //2 RS line of lcd Low
	GPIOA->ODR |=(1<<6);              //3 EN Line of lcd be high  : clock of LCD
	delay(1000000);                   //delay
	GPIOA->ODR &= (~(1<<6));          //drive EN line of lcd be LOW 
}

//printing word of data to lcd
void lcd_string(char *str ,unsigned char len ){ 
	
	//lcd data fucntion in loop for printing string or word of data to lcd
	unsigned char i=0;
	for (i=0;i<len;i++){
		lcd_data(str[i]);
	}
}


//initialisation of lcd at first instance
void lcd_init(void){ 
	lcd_Command(0x28);//cnfiguring lcd in 16 column and 2 row format
	lcd_Command(0x06); // display on cursor off 
	lcd_Command(0x0c);  // autoincrement cursor
	lcd_Command(0x01);  // clear screen
}


int main(void){
	
	RCC -> CR |= (1<<0); //enabling the sys clock
	RCC ->AHB1ENR |= (1<<0) | (1<<1) | (1<<2) ; //ENABLING the clock for the Port A,B,C
	
	/*configuring all the pins as output*/
	GPIOA -> MODER |= (1<<12) | (1<<14) ; //pa6 , pa7 as outputs
	GPIOA -> MODER &= ~((1<<13)) & (~(1<<15));
	
	GPIOB -> MODER |= (1<<12) |(1<<20); // pb6 , pb10 as outputs
	GPIOB -> MODER &=(~(1<<13)) &(~(1<<21));
	

	GPIOC -> MODER |=(1<<14);// pc7 as outputs
	GPIOC -> MODER &=(~(1<<15));

	lcd_init();
	
	while(1){
	lcd_Command(0x80); // move the cursor first row first column
	lcd_string("Embedded",8);
	lcd_Command(0xC0); // move the cursor second row first column
 	lcd_string("Systems",7);
	}
	
	return 0;
}
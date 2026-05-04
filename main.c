#include<stdint.h>
#include<stdio.h>

#define CLOCKSPEED (16000000U)//fixed in cubeide at 16mhz

#define PA2 2U
#define PC13 13U
#define PA5 5U
#define AF1 (0b0001 << 8)

#define RCC_BASE    0x40021000U

#define GPIOA_BASE  0x50000000U
#define GPIOA_ENR   0U

#define GPIOB_BASE	0x50000400U
#define GPIOC_BASE  0x50000800U

#define LED2_PIN    PA5
#define LED2_ENR	GPIOA_ENR

#define BTN_PIN		PC13
#define BTN_ENR		2U

#define USART2_BASE (0x40004400U)
#define USART2_ENR	17U
#define USART2_PIN	PA2 //PA2  alt func = AF1
#define USART2_AF   AF1

#define I2C1_BASE (0x40005400U)



typedef struct  {
	volatile uint32_t RCC_CR;
	volatile uint32_t RCC_ICSCR;
	volatile uint32_t RCC_CFGR;
	volatile uint32_t RCC_PLLCFGR;
	volatile uint32_t reserved1;
	volatile uint32_t reserved2;
	volatile uint32_t RCC_CIER;
	volatile uint32_t RCC_CIFR;
	volatile uint32_t RCC_CICR;
	volatile uint32_t RCC_IOPRSTR;
	volatile uint32_t RCC_AHBRSTR;
	volatile uint32_t RCC_APBRSTR1;
	volatile uint32_t RCC_APBRSTR2;
	volatile uint32_t RCC_IOPENR;
	volatile uint32_t RCC_AHBENR;
	volatile uint32_t RCC_APBENR1;
}RCC_STRUCT;

typedef struct{
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFRL;
	volatile uint32_t AFRH;

}GPIO_STRUCT;


typedef struct{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t CR3;
	volatile uint32_t BRR;
	volatile uint32_t GTPR;
	volatile uint32_t RTOR;
	volatile uint32_t RQR;
	volatile uint32_t ISR;
	volatile uint32_t ICR;
	volatile uint32_t RDR;
	volatile uint32_t TDR;
	volatile uint32_t PRESC;
}USART_STRUCT;


typedef struct{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t OAR1;
	volatile uint32_t OAR2;
	volatile uint32_t TIMINGR;
	volatile uint32_t TIMEOUTR;
	volatile uint32_t ISR;
	volatile uint32_t ICR;
	volatile uint32_t PECR;
	volatile uint32_t RXDR;
	volatile uint32_t TXDR;

} I2C_STRUCT;

#define RCC		((RCC_STRUCT*)  (RCC_BASE))
#define GPIOA 	((GPIO_STRUCT*) (GPIOA_BASE))
#define GPIOB 	((GPIO_STRUCT*) (GPIOB_BASE))
#define GPIOC 	((GPIO_STRUCT*) (GPIOC_BASE))
#define USART2	((USART_STRUCT*) USART2_BASE)
#define I2C1	((I2C_STRUCT*)   (I2C1_BASE))


void initLED();
void initBTN();
void initUSART2();

void buttonInput();
void atfPrint(char *s);

void ledON();
void ledOFF();


void shortDelay();
void longDelay();

uint32_t getBaud(void);

int main(){

	initLED();
	initBTN();
	initUSART2();



    while(1){
    	buttonInput();

    }

}



void initLED(){
	RCC->RCC_IOPENR |= (1<<GPIOA_ENR);
	GPIOA->MODER = (GPIOA->MODER & ~(1<<11)) | (1<<10); // set pin 5 to general output
}

void ledON(){
	GPIOA->BSRR = (1<<5);
}
void ledOFF(){
	GPIOA->BSRR = (1<<21);
}



void initBTN(){
	RCC->RCC_IOPENR |= (1<<2);
	GPIOC->MODER &= ~(0b11<<26); // set bit 26 and 27 to 0 to become input
}

void buttonInput(){
	if(!(GPIOC->IDR & (1<<13))){
		ledON();
		atfPrint("hello world\r\n");
		longDelay();
		ledOFF();
	}
}

void initUSART2(){
	RCC->RCC_IOPENR |= (1<<GPIOA_ENR);
	RCC->RCC_APBENR1 |= (1<<USART2_ENR);

	GPIOA->MODER = (GPIOA->MODER & ~(1<<4)) | (1<<5); // alternate function mode

	GPIOA->AFRL = (USART2_AF); // alternate function
	USART2->BRR = getBaud();
	USART2->CR1 = (1<<3); //enable transmitter
	USART2->CR1 |= (1<<0); // enable USART // must be last
}

void atfPrint(char *s){
	for(int i = 0; i<1024; i++){
		while(!(USART2->ISR & (1 << 7)));
		USART2->TDR = s[i];
		if (s[i] == '\0') break;
	}
}

uint32_t getBaud(void){ return (CLOCKSPEED / 9600U);}
void shortDelay(){for(volatile int i=0; i<500000; i++){}}
void longDelay(){for(volatile int i=0; i <10000000; i++){}}





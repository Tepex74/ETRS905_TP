#include <stdio.h>
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"
#include "Application.h"

int main(void){

	ONEWIRE_PINOUT capteur = { .port = GPIOA, .pin = 8 };
	float    temperature;
	uint16_t rapport;

	FPU_Init();
	GPIO_Init();
	TIM2_Init();
	USART2_Init();
	SYSTICK_Init();
	App_Init(&capteur);

	while(1){
		SYSTICK_Delay(1000);
		App_Blinking_Led();

		temperature = App_Temperature(&capteur);
		rapport     = App_Luminosite(temperature, 23, 25);

		printf("Temperature : %.2f C\n\r", temperature);
		printf("Rapport cyclique : %d.%d %%\n\r", rapport / 10, rapport % 10);
	}
}

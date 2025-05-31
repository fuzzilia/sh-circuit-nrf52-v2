/* Template app on which you can build your own. */

#include "ch32v003fun.h"
#include "ch32v003_GPIO_branchless.h"
#include "i2c_slave.h"
#include <stdio.h>

volatile uint8_t i2c_registers[12] = {0x00};

#define GPIOv_from_PORT_PIN_SW1 GPIOv_from_PORT_PIN(GPIO_port_D, 4)
#define GPIOv_from_PORT_PIN_SW2 GPIOv_from_PORT_PIN(GPIO_port_D, 0)
#define GPIOv_from_PORT_PIN_SW3 GPIOv_from_PORT_PIN(GPIO_port_C, 0)
#define GPIOv_from_PORT_PIN_SW4 GPIOv_from_PORT_PIN(GPIO_port_C, 3)
#define GPIOv_from_PORT_PIN_SW5 GPIOv_from_PORT_PIN(GPIO_port_C, 4)
#define GPIOv_from_PORT_PIN_SW6 GPIOv_from_PORT_PIN(GPIO_port_C, 5)
#define GPIOv_from_PORT_PIN_SW7 GPIOv_from_PORT_PIN(GPIO_port_C, 6)

int main()
{
	SystemInit();

	SetupI2CSlave(0x19, i2c_registers, sizeof(i2c_registers));

	GPIO_port_enable(GPIO_port_A);
	GPIO_port_enable(GPIO_port_C);
	GPIO_port_enable(GPIO_port_D);

	// Switch.
	GPIO_pinMode(GPIOv_from_PORT_PIN_SW1, GPIO_pinMode_I_pullUp, GPIO_Speed_In);
	GPIO_pinMode(GPIOv_from_PORT_PIN_SW2, GPIO_pinMode_I_pullUp, GPIO_Speed_In);
	GPIO_pinMode(GPIOv_from_PORT_PIN_SW3, GPIO_pinMode_I_pullUp, GPIO_Speed_In);
	GPIO_pinMode(GPIOv_from_PORT_PIN_SW4, GPIO_pinMode_I_pullUp, GPIO_Speed_In);
	GPIO_pinMode(GPIOv_from_PORT_PIN_SW5, GPIO_pinMode_I_pullUp, GPIO_Speed_In);
	GPIO_pinMode(GPIOv_from_PORT_PIN_SW6, GPIO_pinMode_I_pullUp, GPIO_Speed_In);
	GPIO_pinMode(GPIOv_from_PORT_PIN_SW7, GPIO_pinMode_I_pullUp, GPIO_Speed_In);

	// Joystick.
	GPIO_pinMode(GPIOv_from_PORT_PIN(GPIO_port_A, 1), GPIO_pinMode_I_analog, GPIO_Speed_In);
	GPIO_pinMode(GPIOv_from_PORT_PIN(GPIO_port_A, 2), GPIO_pinMode_I_analog, GPIO_Speed_In);
	GPIO_ADCinit();

	// I2Cの内容は次の通り。
	// 0bit : 0x0F
	// 1bit : SW1
	// 2bit : SW2
	// 3bit : SW3
	// 4bit : SW4
	// 5bit : SW5
	// 6bit : SW6
	// 7bit : SW7
	// 8bit : joystick_horizontal >> 8
	// 9bit : joystick_horizontal & 0xFF
	// 10bit : joystick_horizontal >> 8
	// 11bit : joystick_horizontal & 0xFF
	i2c_registers[0] = 0x0F;

	// printf("Initialized!\r\n");

	while(1)
	{
		// Switch.
		i2c_registers[1] = !GPIO_digitalRead(GPIOv_from_PORT_PIN_SW1);
		i2c_registers[2] = !GPIO_digitalRead(GPIOv_from_PORT_PIN_SW2);
		i2c_registers[3] = !GPIO_digitalRead(GPIOv_from_PORT_PIN_SW3);
		i2c_registers[4] = !GPIO_digitalRead(GPIOv_from_PORT_PIN_SW4);
		i2c_registers[5] = !GPIO_digitalRead(GPIOv_from_PORT_PIN_SW5);
		i2c_registers[6] = !GPIO_digitalRead(GPIOv_from_PORT_PIN_SW6);
		i2c_registers[7] = !GPIO_digitalRead(GPIOv_from_PORT_PIN_SW7);

		// 左右.
		uint16_t joystick_horizontal = GPIO_analogRead(GPIO_Ain0_A2);
		i2c_registers[8] = joystick_horizontal >> 8;
		i2c_registers[9] = joystick_horizontal & 0xFF;
		// 上下.
		uint16_t joystick_vertical = GPIO_analogRead(GPIO_Ain1_A1);
		i2c_registers[10] = joystick_vertical >> 8;
		i2c_registers[11] = joystick_vertical & 0xFF;

		Delay_Ms(50);
	}
}

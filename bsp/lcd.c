/*
 * lcd.c
 *
 *  Created on: Jun 23, 2026
 *      Author: shiva
 */


#include "lcd.h"


static void write_4_bits(uint8_t value);

static void lcd_enable(void);

static void mdelay(uint32_t cnt);

static void udelay(uint32_t cnt);




void lcd_send_command(uint8_t cmd)
{
	// RS = 0 ; For LCD command
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET) ;

	// RnW =  ; Writing to LCD
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);

	write_4_bits( cmd >> 4 );

	write_4_bits( cmd & 0x0F );

}


/*
 * This function sends a character to the led
 * Here we used 4 bit parallel data transmission
 * First higher nibble of the data will sent on the data line D4 D5 D6 D7
 * then lower nibble of the data will sent on the data line D4 D5 D6 D7
 *
 */

void lcd_send_char(uint8_t data)
{
	// RS = 0 ; For LCD command
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET) ;

	// RnW =  ; Writing to LCD
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);


	write_4_bits( data >> 4 ); // Higher Nibble

	write_4_bits( data & 0x0F ); // Lower Nibble

}


void lcd_print_string(char *message)
{
	do
	{
		lcd_send_char((uint8_t)*message ++);

	}while(*message != '\0') ;

}


void lcd_init(void)
{
	// 1. Configure the GPIO pins which are used for lcd connection

	GPIO_Handle_t lcd_signal ;

	lcd_signal.pGPIOx = LCD_GPIO_PORT ;
	lcd_signal.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT ;
	lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_RS ;
	lcd_signal.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP ;
	lcd_signal.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD ;
	lcd_signal.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST ;

	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_RW ;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_EN ;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_D4 ;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_D5 ;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_D6 ;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_PinConfig.GPIO_PinNumber = LCD_GPIO_D7 ;
	GPIO_Init(&lcd_signal);


	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D4, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D5, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D6, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D7, GPIO_PIN_RESET);


	// 2. DO the LCD Initialization
	mdelay(40);

	// RS = 0 ; For LCD command
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET) ;

	// RnW =  ; Writing to LCD
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);

	write_4_bits(0x3);

	mdelay(5);

	write_4_bits(0x3);

	udelay(150);

	write_4_bits(0x3);

	write_4_bits(0x2);

	// Function set command
	lcd_send_command(LCD_CMD_4DL_2N_5X8F);

	// DIsplay On and Cursor ON
	lcd_send_command(LCD_CMD_DON_CURON);

	// Display Clear
	lcd_display_clear();

	// Entry Mode set
	lcd_send_command(LCD_CMD_INCADD);

}


/*
 *   Set Lcd to a specified location given by a row and column information
 *   Row Number ( 1 to 2 )
 *   Column Number ( 1 to 16 ) Assuming a 2 x 16 character display
 *
 */

void lcd_set_cursor(uint8_t row , uint8_t column )
{
	column -- ;
	switch(row)
	{
	case 1:


	case 2:


	}
}

void lcd_display_clear()
{
	// Display clear
	write_4_bits(LCD_CMD_DIS_CLEAR) ;

	// Wait 2ms
	mdelay(2);

}


/* Cursor Returns to home position */
void lcd_display_return_home(void)
{

	lcd_send_command(LCD_CMD_DIS_RETURN_HOME);

	// wait for 2ms
	mdelay(2);

}


// Write 4 bits of data / command on to D4,D5,D6,D7 lines

static void write_4_bits(uint8_t value)
{
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D4, ( ( value >> 0 ) & 0x1 )) ;
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D5, ( ( value >> 1 ) & 0x1 )) ;
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D6, ( ( value >> 2 ) & 0x1 )) ;
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D7, ( ( value >> 3 ) & 0x1 )) ;

	lcd_enable();

}


static void lcd_enable(void)
{
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_SET);
	mdelay(10);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_RESET);
	mdelay(100); /* Execution time is 37 us */

}


static void mdelay(uint32_t cnt)
{
	for (uint32_t i = 0 ; i < ( cnt * 1000 ) ; i ++ );
}

static void udelay(uint32_t cnt)
{
	for (uint32_t i = 0 ; i < ( cnt * 1 ) ; i ++ );
}

#ifndef HEAD_H

#define HEAD_H

#include <LPC21xx.h>

void delay_ms(unsigned int ms);
void delay_sec(unsigned int sec);


void uart0_init(unsigned int baud);
void uart0_tx(unsigned char data);
unsigned char uart0_rx(void);
void uart0_tx_string(char *ptr);
void uart0_int(int num);


void adc_init(void);
unsigned int adc_read(unsigned int ch_num);


void lcd_init(void);
void lcd_data(unsigned char data);
void lcd_cmnd(unsigned char cmnd);
void lcd_string(char *p);
void lcd_int(int num);

#endif


#include "head.h"
#include <lpc21xx.h>

#define GREEN  (1 << 17)
#define YELLOW (1 << 18)
#define RED    (1 << 19)

#define WATER_PIN (1 << 5)


#define WATER_ACTIVE_LEVEL 0


#define SOIL_DRY_ADC 900
#define SOIL_WET_ADC 300

#define TEMP_LIMIT 400
#define LIGHT_LIMIT 15
#define SOIL_LIMIT 30

unsigned int temp_adc;
unsigned int ldr_adc;
unsigned int soil_adc;

unsigned int temperature_x10;
unsigned int light_percent;
unsigned int soil_percent;

unsigned int water_detected;

unsigned int warning_flag;
unsigned int danger_flag;

void gpio_init(void)
{
    
    PINSEL1 &= ~(3 << 2);
    PINSEL1 &= ~(3 << 4);
    PINSEL1 &= ~(3 << 6);

   
    PINSEL0 &= ~(3 << 10);

  
    IODIR0 |= GREEN | YELLOW | RED;

    IODIR0 &= ~WATER_PIN;

    IOCLR0 = GREEN | YELLOW | RED;
}

void led_control(unsigned int status)
{
    IOCLR0 = GREEN | YELLOW | RED;

    if(status == 0)
        IOSET0 = GREEN;

    else if(status == 1)
        IOSET0 = YELLOW;

    else
        IOSET0 = RED;
}

void read_sensors(void)
{
    
    temp_adc = adc_read(1);
    ldr_adc = adc_read(2);
    soil_adc = adc_read(3);

    
    temperature_x10 = (temp_adc * 3300) / 1023;

    light_percent = (ldr_adc * 100) / 1023;

    
    if(soil_adc >= SOIL_DRY_ADC)
        soil_percent = 0;

    else if(soil_adc <= SOIL_WET_ADC)
        soil_percent = 100;

    else
        soil_percent =
        ((SOIL_DRY_ADC - soil_adc) * 100) /
        (SOIL_DRY_ADC - SOIL_WET_ADC);

   
    if(((IOPIN0 & WATER_PIN) != 0) == WATER_ACTIVE_LEVEL)
        water_detected = 1;
    else
        water_detected = 0;
}

void check_conditions(void)
{
    warning_flag = 0;
    danger_flag = 0;

    /* High temperature */
    if(temperature_x10 >= TEMP_LIMIT)
        danger_flag = 1;

    /* Dry soil */
    if(soil_percent < SOIL_LIMIT)
        warning_flag = 1;

    /*Low light */
    if(light_percent < LIGHT_LIMIT)
        warning_flag = 1;

    /* Water detection  */
    if(water_detected == 1)
        danger_flag = 1;
}

void display_lcd(void)
{
    lcd_cmnd(0x01);

   
    if(water_detected == 1)
    {
        lcd_cmnd(0x80);
        lcd_string("Water Found");

        lcd_cmnd(0xC0);
        lcd_string("Status: ALERT");
    }

    /* Highhhhhhh temperature */
    else if(temperature_x10 >= TEMP_LIMIT)
    {
        lcd_cmnd(0x80);
        lcd_string("Temp : ");

        lcd_int(temperature_x10 / 10);
        lcd_data('.');
        lcd_int(temperature_x10 % 10);
        lcd_string(" C");

        lcd_cmnd(0xC0);
        lcd_string("Status: HOT");
    }

    /* Lowwwwww light */
    else if(light_percent < LIGHT_LIMIT)
    {
        lcd_cmnd(0x80);
        lcd_string("Light : LOW");

        lcd_cmnd(0xC0);
        lcd_string("Status: DARK");
    }

    /* Dry soil */
    else if(soil_percent < SOIL_LIMIT)
    {
        lcd_cmnd(0x80);
        lcd_string("Soil : DRY");

        lcd_cmnd(0xC0);
        lcd_string("Status: WATER");
    }

    /* Nrml condition */
    else
    {
        lcd_cmnd(0x80);
        lcd_string("Temp : ");

        lcd_int(temperature_x10 / 10);
        lcd_data('.');
        lcd_int(temperature_x10 % 10);
        lcd_string(" C");

        lcd_cmnd(0xC0);
        lcd_string("Status: SAFE");
    }
}

void display_uart(void)
{
    uart0_tx_string("\r\n--------------------------\r\n");

    uart0_tx_string("SMART FARMING SYSTEM\r\n");

    uart0_tx_string("--------------------------\r\n");

    uart0_tx_string("Temperature : ");

    uart0_int(temperature_x10 / 10);
    uart0_tx('.');
    uart0_int(temperature_x10 % 10);

    uart0_tx_string(" C\r\n");



  
    uart0_tx_string("Light Level : ");

    if(light_percent < LIGHT_LIMIT)
        uart0_tx_string("LOW\r\n");
    else
        uart0_tx_string("NORMAL\r\n");



  
    uart0_tx_string("Soil Moisture : ");

    uart0_int(soil_percent);
    uart0_tx_string(" %\r\n");

    uart0_tx_string("Water Sensor : ");

    if(water_detected == 1)
        uart0_tx_string("DETECTED\r\n");
    else
        uart0_tx_string("NOT DETECTED\r\n");

    uart0_tx_string("System Status : ");

    if(water_detected == 1)
        uart0_tx_string("ALERT\r\n");

    else if(temperature_x10 >= TEMP_LIMIT)
        uart0_tx_string("HOT\r\n");

    else if(light_percent < LIGHT_LIMIT)
        uart0_tx_string("DARK\r\n");

    else if(soil_percent < SOIL_LIMIT)
        uart0_tx_string("WATER\r\n");

    else
        uart0_tx_string("SAFE\r\n");

    uart0_tx_string("LED Status : ");

    if(danger_flag == 1)
        uart0_tx_string("RED\r\n");

    else if(warning_flag == 1)
        uart0_tx_string("YELLOW\r\n");

    else
        uart0_tx_string("GREEN\r\n");

    uart0_tx_string("--------------------------\r\n");
}

int main(void)
{
    unsigned int system_status;

    VPBDIV = 0;

    gpio_init();

    adc_init();

    uart0_init(9600);

    lcd_init();

    lcd_string("SMART FARMING");

    lcd_cmnd(0xC0);

    lcd_string("MONITORING");

    delay_ms(500);

    while(1)
    {
        read_sensors();

        check_conditions();

        if(danger_flag == 1)
            system_status = 2;

        else if(warning_flag == 1)
            system_status = 1;

        else
            system_status = 0;

        led_control(system_status);

        display_lcd();

        display_uart();
        delay_ms(500);
    }
}

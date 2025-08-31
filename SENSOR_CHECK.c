/*
 * File:   ultasonic project.c
 * Author: Admin
 *
 * Created on 19 August, 2025, 10:09 PM
 */
// CONFIG1
#pragma config FOSC = INTRC_NOCLKOUT// Oscillator Selection bits (INTOSCIO oscillator: I/O function on RA6/OSC2/CLKOUT pin, I/O function on RA7/OSC1/CLKIN)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled and can be enabled by SWDTEN bit of the WDTCON register)
#pragma config PWRTE = ON       // Power-up Timer Enable bit (PWRT enabled)
#pragma config MCLRE = ON       // RE3/MCLR pin function select bit (RE3/MCLR pin function is MCLR)
#pragma config CP = OFF         // Code Protection bit (Program memory code protection is disabled)
#pragma config CPD = OFF        // Data Code Protection bit (Data memory code protection is disabled)
#pragma config BOREN = OFF      // Brown Out Reset Selection bits (BOR disabled)
#pragma config IESO = ON        // Internal External Switchover bit (Internal/External Switchover mode is enabled)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enabled bit (Fail-Safe Clock Monitor is enabled)
#pragma config LVP = OFF        // Low Voltage Programming Enable bit (RB3 pin has digital I/O, HV on MCLR must be used for programming)

// CONFIG2
#pragma config BOR4V = BOR40V   // Brown-out Reset Selection bit (Brown-out Reset set to 4.0V)
#pragma config WRT = OFF        // Flash Program Memory Self Write Enable bits (Write protection off)

#include <xc.h>
#define _XTAL_FREQ 4000000

int count=0,value,distance;
void delay(unsigned int a);
void enable();
void command(char value);
void print(char *);
void data(char a);
void buzzer(int);


void main(void) 
{
    PORTA=0x00;
    TRISA=0x01;
    PORTD=PORTE=0x00;
    TRISD=TRISE=0x00;PORTC=TRISC=0x00;
    ANSEL=ANSELH=0x00;
    T1CON=0x00;
    T2CON=0x05;
    PR2=124;
    CCP1CON=0x0C;
    command(0x02);
    command(0x28);
    command(0x0E);
    command(0x80);
   // data('a');   
    while(1)
    {
    RA1=1;
     __delay_us(10);
     RA1=0;  
     while(RA0==0);
      TMR1=0;
      TMR1ON=1;      
      while(RA0==1);
         TMR1ON=0;  
     
      value=TMR1;
     command(0x80);
     //value=333;
     distance= value/58; 
    data(distance/100+48);
     data(distance/10%10+48);
     data(distance%10+48);
     data('c');
     data('m');
     __delay_ms(50);
    if(distance>10)
    {
        buzzer(0);
    }
    else if(distance<10&&distance>=7)
    {
        buzzer(250);
    }
    else if(distance<4&&distance>=1)
    {
       buzzer(400); 
    }
    }}

void delay(unsigned int a)
{
    for(int i=0;i<=a;i++);
}
void enable()
{
        RE1=1;
        delay(50);
        RE1=0;
        delay(50);
}
void command(char value)
{
    RE0=0;
   // PORTD&=0x0F;
    PORTD=((value)&0xF0);
    enable();
    //PORTD&=0x0F;
    PORTD=((value)&0x0F)<<4;
    enable();
}
void data(char a)
{
    RE0=1;
    //PORTD&=0x0F;
    PORTD=((a)&0xF0);
    enable();
    //PORTD&=0x0F;
    PORTD=((a)&0x0F)<<4;
    enable();
 }
void print(char *s)
     {
         for(int i=0;s[i]!='\0';i++)
         {
             data(s[i]);
         }
     }
void buzzer(int value)
{
 if(value==0)
 {
   CCPR1L=0; 
 }
 else
 {
     CCPR1L=value>>2;
     CCP1CON|=(value&0x03)<<4;
    // PORTC=CCP1CON;
 }
}

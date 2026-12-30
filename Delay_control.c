/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.c

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */
//#include <stddef.h>                     // Defines NULL
//#include <stdbool.h>                    // Defines true
//#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "app.h"
#include "Delay_control.h"
#include "Uart_Community.h"


long gTimerRunning;
int MS1cnt;
unsigned int delayTick;


// ½Ã½ºÅÛ Å¬·° ÁÖÆÄ¼ö¿¡ ¸Â´Â ½Ã°£À» Á¤ÀÇ
#define CORE_TIMER_TICKS_PER_MS (SYS_CLK_FREQ / 2000)   // 1ms 
#define CORE_TIMER_TICKS_PER_US (SYS_CLK_FREQ / 2000000) // 1us 

// 
#define GetCoreTimer()           _CP0_GET_COUNT()
#define SetCoreTimer(value)      _CP0_SET_COUNT(value)

// 1ms 
void DelayMs(unsigned int milliseconds) {
    uint32_t startTime = GetCoreTimer();
    uint32_t waitTime = milliseconds * CORE_TIMER_TICKS_PER_MS;

    while ((GetCoreTimer() - startTime) < waitTime) {
        // (busy-wait loop)
    }
}

// 1us 
void DelayUs(unsigned int microseconds) {
    uint32_t startTime = GetCoreTimer();
    uint32_t waitTime = microseconds * CORE_TIMER_TICKS_PER_US;

    while ((GetCoreTimer() - startTime) < waitTime) {
        // (busy-wait loop)
    }
}


void delay_u(int count)
{
	unsigned char i;
	unsigned int j;

	for(j = 0 ; j < count ; j++)
	{
		for(i = 0; i < 10 ; i++){Nop();} // 17
	}
}

void delay_uu(int count)
{
	unsigned char i;
	unsigned int j;

	for(j = 0 ; j < count ; j++)
	{
		for(i = 0; i < 15 ; i++){Nop();}
	}
}

void delay_m(int count)
{
	unsigned int i;
	unsigned int j;

	for(j = 0 ; j < count ; j++)
	{
        for(i = 0 ; i < 25000 ; i++){Nop();}
        //for(i = 0 ; i < 20000 ; i++){Nop();}
	}
}


/*#define CORE_TIMER_FREQ 100000000UL  // SYSCLK/2 = 100 MHz

// ë§ˆì´í¬ë¡œì´ˆ ë‹¨ìœ„ ë”œë ˆì´
void delay_us(uint32_t us)
{
    uint32_t start, targetTicks;

    // 1us = 100 ticks (100 MHz)
    targetTicks = (CORE_TIMER_FREQ / 1000000) * us;

    start = _CP0_GET_COUNT();
    while ((_CP0_GET_COUNT() - start) < targetTicks);
}

// ë°€ë¦¬ì´ˆ ë‹¨ìœ„ ë”œë ˆì´
void delay_ms(uint32_t ms)
{
    while (ms--)
    {
        delay_us(1000);  // 1ms = 1000us
    }
}*/


/* *****************************************************************************
 End of File
 */

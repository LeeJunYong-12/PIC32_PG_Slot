/*******************************************************************************
 System Interrupts File

  File Name:
    system_interrupt.c

  Summary:
    Raw ISR definitions.

  Description:
    This file contains a definitions of the raw ISRs required to support the
    interrupt sub-system.

  Summary:
    This file contains source code for the interrupt vector functions in the
    system.

  Description:
    This file contains source code for the interrupt vector functions in the
    system.  It implements the system and part specific vector "stub" functions
    from which the individual "Tasks" functions are called for any modules
    executing interrupt-driven in the MPLAB Harmony system.

  Remarks:
    This file requires access to the systemObjects global data structure that
    contains the object handles to all MPLAB Harmony module objects executing
    interrupt-driven in the system.  These handles are passed into the individual
    module "Tasks" functions to identify the instance of the module to maintain.
 *******************************************************************************/

// DOM-IGNORE-BEGIN
/*******************************************************************************
Copyright (c) 2011-2014 released Microchip Technology Inc.  All rights reserved.

Microchip licenses to you the right to use, modify, copy and distribute
Software only when embedded on a Microchip microcontroller or digital signal
controller that is integrated into your product or third party product
(pursuant to the sublicense terms in the accompanying license agreement).

You should refer to the license agreement accompanying this Software for
additional information regarding your rights and obligations.

SOFTWARE AND DOCUMENTATION ARE PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND,
EITHER EXPRESS OR IMPLIED, INCLUDING WITHOUT LIMITATION, ANY WARRANTY OF
MERCHANTABILITY, TITLE, NON-INFRINGEMENT AND FITNESS FOR A PARTICULAR PURPOSE.
IN NO EVENT SHALL MICROCHIP OR ITS LICENSORS BE LIABLE OR OBLIGATED UNDER
CONTRACT, NEGLIGENCE, STRICT LIABILITY, CONTRIBUTION, BREACH OF WARRANTY, OR
OTHER LEGAL EQUITABLE THEORY ANY DIRECT OR INDIRECT DAMAGES OR EXPENSES
INCLUDING BUT NOT LIMITED TO ANY INCIDENTAL, SPECIAL, INDIRECT, PUNITIVE OR
CONSEQUENTIAL DAMAGES, LOST PROFITS OR LOST DATA, COST OF PROCUREMENT OF
SUBSTITUTE GOODS, TECHNOLOGY, SERVICES, OR ANY CLAIMS BY THIRD PARTIES
(INCLUDING BUT NOT LIMITED TO ANY DEFENSE THEREOF), OR OTHER SIMILAR COSTS.
 *******************************************************************************/
// DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "system/common/sys_common.h"
#include "app.h"
#include "system_definitions.h"
#include "io_define.h"
#include "Uart_Community.h"


// *****************************************************************************
// *****************************************************************************
// Section: System Interrupt Vector Functions
// *****************************************************************************
// *****************************************************************************
 
void __ISR(_UART1_TX_VECTOR, ipl3AUTO) _IntHandlerDrvUsartTransmitInstance0(void)
{
    DRV_USART_TasksTransmit(sysObj.drvUsart0);
}
void __ISR(_UART1_RX_VECTOR, ipl3AUTO) _IntHandlerDrvUsartReceiveInstance0(void)
{
    PROTOCOL_DATA[0] = U1RXREG;

//    printf("%s", PROTOCOL_DATA);
    
    /* Clear up the interrupt flag */    
    IFS3bits.U1RXIF = 0;    
}
void __ISR(_UART1_FAULT_VECTOR, ipl3AUTO) _IntHandlerDrvUsartErrorInstance0(void)
{
    DRV_USART_TasksError(sysObj.drvUsart0);
}
 
 

 
/*void __ISR(_UART2_TX_VECTOR, ipl4AUTO) _IntHandlerDrvUsartTransmitInstance1(void)
{ 
    DRV_USART_TasksTransmit(sysObj.drvUsart1);
}*/

#if 0
void __ISR(_UART2_RX_VECTOR, ipl4AUTO) _IntHandlerDrvUsartReceiveInstance1(void)
{
    char rxByte;

    // RX FIFO 안에 데이터가 남아있을 때까지 반복
    while(U2STAbits.URXDA)
    {
        rxByte = U2RXREG;  // 수신 버퍼에서 1바이트 읽기
        RX_DATA[Rx_Count++] = rxByte;

        // '\n' 들어오면 패킷 완성
        if(rxByte == '\n')
        {
            buff_full = 1;
            break;
        }
    }

    // 인터럽트 플래그 클리어
    IFS4CLR = _IFS4_U2RXIF_MASK;
}

//#else
void __ISR(_UART2_RX_VECTOR, ipl4AUTO) _IntHandlerDrvUsartReceiveInstance1(void)
{
    char i;
    PROTOCOL_DATA[0] = U2RXREG;
    while((U2STA & 0x00000100) == 0);

    for(i = 0; i < 9  ; i++)
    {
        RX_DATA[Rx_Count++] = (char)PROTOCOL_DATA[i];
        if(PROTOCOL_DATA[i] != '\n' ){ buff_full = 1; break;}
    }

    /* Clear up the interrupt flag */
    IFS4bits.U2RXIF = 0;
}
#endif

/*void __ISR(_UART2_FAULT_VECTOR, ipl4AUTO) _IntHandlerDrvUsartErrorInstance1(void)
{
    DRV_USART_TasksError(sysObj.drvUsart1);
} 
*/


 
void __ISR(_CHANGE_NOTICE_A_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortA(void)
{
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_A);
}
   void __ISR(_CHANGE_NOTICE_G_VECTOR, ipl1AUTO) _IntHandlerChangeNotification_PortG(void)
{
    PLIB_INT_SourceFlagClear(INT_ID_0,INT_SOURCE_CHANGE_NOTICE_G);
}

void __ISR(_EXTERNAL_1_VECTOR, IPL2AUTO) _IntHandlerExternalInterruptInstance0(void)
{
    GlobalSetting1.INT_Count++; 
    PLIB_INT_SourceFlagClear(INT_ID_0, INT_SOURCE_EXTERNAL_1);    
    //printf("INT_Count %d!!!!!!!!!!\r\n", GlobalSetting1.INT_Count);
}


void __ISR(_TIMER_1_VECTOR, ipl1AUTO) IntHandlerDrvTmrInstance0(void)
{
    DRV_TMR_Tasks(sysObj.drvTmr0);
}
void __ISR(_TIMER_2_VECTOR, ipl4AUTO) IntHandlerDrvTmrInstance1(void)
{
    DRV_TMR_Tasks(sysObj.drvTmr1);
}



  void __ISR(_ETHERNET_VECTOR, ipl7AUTO) _IntHandler_ETHMAC(void) //void __ISR(_ETHERNET_VECTOR, ipl2AUTO) _IntHandler_ETHMAC(void)
{
    DRV_ETHMAC_Tasks_ISR((SYS_MODULE_OBJ)0);
}

/* This function is used by ETHMAC driver */
bool SYS_INT_SourceRestore(INT_SOURCE src, int level)
{
    if(level)
    {
        SYS_INT_SourceEnable(src);
    }

    return level;
}

/*******************************************************************************
 End of File
*/

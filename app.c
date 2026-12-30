/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    app.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/

// *****************************************************************************
// Section: Included Files
// *****************************************************************************

#include "app.h"
#include "io_define.h"
#include "Delay_control.h"
#include "SocketCommu.h"
#include "ExternalControl.h"
#include "Uart_Community.h"
#include "DPM7K_SPI.h"

// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************

char versend_Flag;
extern unsigned char B_TimeOut;

APP_DATA appData;

// *****************************************************************************
// Section: Application Local Functions
// *****************************************************************************
int32_t _APP_ParseUrl(char *uri, char **host, char **path, uint16_t * port);

DRV_HANDLE myHandle2;
unsigned char KeyOn;

#if 0
// Timer interupt
void tmrISR2(uintptr_t context, uint32_t alarmCount)
{
    Timer_Loop1++;
	if ((Timer_Loop1 % 40) == 0) // every 1sec
    {
        ETInfo.ET_Current_chk = 1;
    }
    else
    {
        ETInfo.ET_Current_chk = 0;
    }

	// 50ms (25ms × 2 = 50ms)
    if ((Timer_Loop1 % 2) == 0)
    {
        ETInfo.ET_Temp_chk = 1;
    }
    else
    {
        ETInfo.ET_Temp_chk = 0;
    }
}

// 초기화
void APP_Initialize(void)
{
    appData.state = APP_STATE_INIT;
    appData.socket = INVALID_SOCKET;
    GlobalSetting1.gm_Initialize_flag = 0;

    divider = 9895; // 25 ms

    // Timer2 open
    myHandle2 = DRV_TMR_Open(DRV_TMR_INDEX_1, DRV_IO_INTENT_EXCLUSIVE);

    // Set the cycle only once
    PLIB_TMR_Period16BitSet(TMR_ID_2, divider); 

    // Register interrupt
    DRV_TMR_AlarmRegister(myHandle2, divider, true, 0, tmrISR2);

    // Timer Start
    DRV_TMR_Start(myHandle2);
}

#else
// Timer interrupt
void tmrISR2(uintptr_t context, uint32_t alarmCount)
{
    Timer_Loop1++;

    // 1sec (100ms × 10 = 1sec)
    if ((Timer_Loop1 % 13) == 0)
    {
        ETInfo.ET_Current_chk = 1;
    }
    else
    {
        ETInfo.ET_Current_chk = 0;
    }

    // 300ms (100ms × 3 = 300ms)
    if ((Timer_Loop1 % 3) == 0)
    {
        ETInfo.ET_Temp_chk = 1;
    }
    else
    {
        ETInfo.ET_Temp_chk = 0;
    }
}


// 초기화
void APP_Initialize(void)
{
    appData.state = APP_STATE_INIT;
    appData.socket = INVALID_SOCKET;
    GlobalSetting1.gm_Initialize_flag = 0;

    divider = 39580; //100ms // 19790; // 50 ms (기존 39580 의 절반)

    // Timer2 open
    myHandle2 = DRV_TMR_Open(DRV_TMR_INDEX_1, DRV_IO_INTENT_EXCLUSIVE);

    // Set the cycle only once
    PLIB_TMR_Period16BitSet(TMR_ID_2, divider);

    // Register interrupt
    DRV_TMR_AlarmRegister(myHandle2, divider, true, 0, tmrISR2);

    // Timer Start
    DRV_TMR_Start(myHandle2);
}

#endif

#if 1
// ==== APP_Tasks() top global/static variables ====
// For managing reception status
static bool rxInProgress = false;
static unsigned int rxExpectedLen = 0;
static unsigned int rxReceivedLen = 0;
static unsigned char vReadBuff[80000]; 
#endif

/* Non-blocking Harmony system timer helpers (replaces blocking delay_m) */
static bool verDelayActive = false;
static uint32_t verDelayStart = 0;
static bool reconnectDelayActive = false;
static uint32_t reconnectDelayStart = 0;
static bool connectWaitActive = false;
static uint32_t connectStartTick = 0;

static bool APP_TickElapsed(uint32_t startTick, uint32_t delayMs)
{
    uint32_t freq = SYS_TMR_TickCounterFrequencyGet();
    uint32_t waitTicks = (freq > 0U) ? ((freq * delayMs) / 1000U) : delayMs;
    return ((uint32_t)(SYS_TMR_TickCountGet() - startTick) >= waitTicks);
}

void APP_Tasks ( void )
{
	SYS_STATUS          	tcpipStat;
	const char          		*netName, *netBiosName;
	static IPV4_ADDR    	dwLastIP[2] = { {-1}, {-1} };
	IPV4_ADDR           	ipAddr;
	TCPIP_NET_HANDLE    	netH;
	int                 		i, nNets;

	/* Check the application's current state. */
	switch ( appData.state )
	{
	/* Application's initial state. */
		case APP_STATE_INIT:
		{
			if (reconnectDelayActive)
			{
				if (!APP_TickElapsed(reconnectDelayStart, 500U))
				{
					break;
				}
				reconnectDelayActive = false;
			}

			tcpipStat = TCPIP_STACK_Status(sysObj.tcpip);
			//tcpipStat = SYS_STATUS_READY;
			if(tcpipStat < 0)
			{   // some error occurred
			//	printf(" APP: TCP/IP stack initialization failed!\r\n");
				appData.state = APP_TCPIP_ERROR;
			}
			else if(tcpipStat == SYS_STATUS_READY)
			{
				// now that the stack is ready we can check the
				// available interfaces
				nNets = TCPIP_STACK_NumberOfNetworksGet();

				for(i = 0; i < nNets; i++)
				{
					netH = TCPIP_STACK_IndexToNet(i);
					netName = TCPIP_STACK_NetNameGet(netH);
					netBiosName = TCPIP_STACK_NetBIOSName(netH);

					(void)netName;
					(void)netBiosName;
				}
				appData.state = APP_TCPIP_WAIT_FOR_IP;
			}
			//printf(" APP: APP_STATE_INIT\r\n");
			GlobalSetting2.LED_Status = 1;
		}
		break;

		case APP_TCPIP_WAIT_FOR_IP:
		{
			// if the IP address of an interface has changed
			// display the new value on the system console
			nNets = TCPIP_STACK_NumberOfNetworksGet();
			//printf("APP_TCPIP_WAIT_FOR_IP\r\n");
			for (i = 0; i < nNets; i++)
			{
				netH = TCPIP_STACK_IndexToNet(i);
				if(!TCPIP_STACK_NetIsReady(netH))
				{
					continue;   // interface not ready yet! ,
				}
				ipAddr.Val = TCPIP_STACK_NetAddress(netH);

				// display the changed IP address
				if(dwLastIP[i].Val != ipAddr.Val)
				{
					dwLastIP[i].Val = ipAddr.Val;
				}
				appData.state = APP_TCPIP_WAITING_FOR_COMMAND;
			}
		}
		break;

		case APP_TCPIP_WAITING_FOR_COMMAND:
		{
            appData.host = SERVER_IP_ADDR;
			//printf("APP_TCPIP_WAITING_FOR_COMMAND\r\n");

			IPV4_ADDR addr;

			TCPIP_Helper_StringToIPAddress(appData.host, &addr);
			appData.socket = TCPIP_TCP_ClientOpen(IP_ADDRESS_TYPE_IPV4,
			                                				TCPIP_HTTP_SERVER_PORT,
			                               					(IP_MULTI_ADDRESS*) &addr);
			if (appData.socket == INVALID_SOCKET)
			{
				//printf("Could not start connection\r\n");
				appData.state = APP_TCPIP_WAITING_FOR_COMMAND;
				//return;
			}
			else
			{
				//printf("Starting connection \r\n");
				appData.state = APP_TCPIP_WAIT_FOR_CONNECTION;
			}
			LED2_HIGH;
		}
		break;

		case APP_TCPIP_WAIT_FOR_CONNECTION:
		{
			if (!connectWaitActive)
			{
				connectWaitActive = true;
				connectStartTick = SYS_TMR_TickCountGet();
			}

			if (!TCPIP_TCP_IsConnected(appData.socket))
			{
				if (APP_TickElapsed(connectStartTick, 1000U))
				{
					connectWaitActive = false;
					GlobalSetting1.gm_Initialize_flag = 0;
					TCPIP_TCP_Close(appData.socket);
					appData.socket = INVALID_SOCKET;
					reconnectDelayActive = true;
					reconnectDelayStart = SYS_TMR_TickCountGet();
					appData.state = APP_STATE_INIT;
				}
				break;
			}

			connectWaitActive = false;
			GlobalSetting1.gm_Initialize_flag = 0;
			versend_Flag = 0;
			verDelayActive = false;
			appData.state = APP_TCPIP_WAIT_FOR_RESPONSE;
		}
		break;
		
		case APP_TCPIP_WAIT_FOR_RESPONSE:
		{
			// Turn off LED status during response wait
			GlobalSetting2.LED_Status = 0;
		
			// Check if TCP socket is still connected
			if (!TCPIP_TCP_IsConnected(appData.socket))
			{
				if (appData.socket != INVALID_SOCKET)
				{
					TCPIP_TCP_Close(appData.socket);
					appData.socket = INVALID_SOCKET;
				}
				connectWaitActive = false;
				appData.state = APP_STATE_INIT;
				versend_Flag = 0;
				verDelayActive = false;
				rxInProgress = false;	// Reset receive progress state
				rxReceivedLen = 0;
				rxExpectedLen = 0;

				memset(vReadBuff, 0, sizeof(vReadBuff));
				break;
			}

			// Send version packet only once after connection (non-blocking)
			if(versend_Flag == 0)
			{
				if (!verDelayActive)
				{
					verDelayActive = true;
					verDelayStart = SYS_TMR_TickCountGet();
					break;
				}
				if (!APP_TickElapsed(verDelayStart, 1500U))
				{
					break;
				}
				verDelayActive = false;
				VersionSend();
				versend_Flag = 1;
				GlobalSetting1.Re_Temp[0] = 0x68; // 0x7B // 251124
				GlobalSetting1.Re_Temp[1] = 0x04;
				GlobalSetting1.Re_Temp[2] = 0x28; // 0x7B;
				GlobalSetting1.Re_Temp[3] = 0x04;
				//printf("versend_Flag_flag\r\n");
				LED2_LOW;
			}

			unsigned short readLen = TCPIP_TCP_GetIsReady(appData.socket);
			while ((readLen > 0) || (rxReceivedLen > 0))
			{
				if (readLen > 0)
				{
					if (rxReceivedLen + readLen > sizeof(vReadBuff))
						readLen = sizeof(vReadBuff) - rxReceivedLen;

					if (readLen > 0)
					{
						unsigned short wGetArrayCount = TCPIP_TCP_ArrayGet(appData.socket, vReadBuff + rxReceivedLen, readLen);
						if (wGetArrayCount >= 1)
						{
							rxReceivedLen += wGetArrayCount;
						}
						else if (rxReceivedLen == 0)
						{
							break;
						}
					}
				}

				if (!rxInProgress)
				{
					if (rxReceivedLen >= sizeof(HEADER_PACKET))
					{
						lpHEADER_PACKET pHeader = (lpHEADER_PACKET)vReadBuff;

						if (pHeader->PacketType == E_OC_FS_WR_PACKET || pHeader->PacketType == E_OC_SRAM_WR_PACKET)
						{
							if (rxReceivedLen < 12)
							{
								/* Wait for full 12-byte header before reading ParaLength */
								readLen = TCPIP_TCP_GetIsReady(appData.socket);
								if (readLen == 0)
									break;
								continue;
							}
							B_TimeOut = 0;
							lpOC_FR_WE_PACKET pPacket = (lpOC_FR_WE_PACKET)vReadBuff;
							rxExpectedLen = pPacket->ParaLength + 12;
							if (rxExpectedLen > sizeof(vReadBuff))
							{
								rxInProgress = false;
								rxReceivedLen = 0;
								rxExpectedLen = 0;
								break;
							}
						}
						else
						{
							rxExpectedLen = rxReceivedLen;
						}
						rxInProgress = true;
					}
					else
					{
						readLen = TCPIP_TCP_GetIsReady(appData.socket);
						if (readLen == 0)
							break;
						continue;
					}
				}

				if (rxInProgress && rxReceivedLen >= rxExpectedLen)
				{
					unsigned int remaining = rxReceivedLen - rxExpectedLen;
					lpHEADER_PACKET pHeader = (lpHEADER_PACKET)vReadBuff;
					if (pHeader->PacketType == E_OC_FS_WR_PACKET)
					{
						OC_FLASH_DATA_Write(vReadBuff, rxExpectedLen); // Handle data write
					}
					else if (pHeader->PacketType == E_OC_SRAM_WR_PACKET)
					{
						OC_SRAM_DATA_Write(vReadBuff, rxExpectedLen); // Handle data write
					}
					else
					{
						if (rxReceivedLen < sizeof(vReadBuff))
							vReadBuff[rxReceivedLen] = '\0';
						ExeScriptCommand(vReadBuff, rxExpectedLen); // Handle command
					}

					rxInProgress = false;
					rxExpectedLen = 0;
					if (remaining > 0)
					{
						memmove(vReadBuff, vReadBuff + (rxReceivedLen - remaining), remaining);
						rxReceivedLen = remaining;
						readLen = TCPIP_TCP_GetIsReady(appData.socket);
						continue;
					}
					rxReceivedLen = 0;
					break;
				}

				readLen = TCPIP_TCP_GetIsReady(appData.socket);
				if (readLen == 0)
					break;
			}
		
			break;
		}
        /* The default state should never be executed. */
        default:
        {
            /* TODO: Handle error in application's state machine. */
            break;
        }
    }
}


/*******************************************************************************
 End of File
 */

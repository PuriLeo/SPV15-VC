/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 18:12:36
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-03 23:52:31
 */



#include "stdint.h" 

#include "kss.h"
#include "delay.h"  
#include "msg.h"
#include  "dsm_api.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[VC OW]"
#include "log.h"
#include "app_config.h"

#include "OneWire_Slave.h"
#include "VC_OneWire_Slave.h"
#include  "VC_Uart_Slave.h" 
#include  "VC_Comm.h"
#include  "Uart_Slave.h"


uart_rec_t  vc_uart_rec;     //recieve data structure
static uint8_t CommandStep =0x00;    //prase step for baozhixin protocol,sofa+sofb+0x02+command+(command+0x02)+0xA5,command is 1 byte,so total 6 bytes at least
uint8_t CurCommand =0x00;    //current command,only 1 byte,so max support 255 command,if need more command,can use 2 bytes or more,just change the protocol and prase function


/// @brief vc uart isr,when receive data from uart,will store data to recive buffer and update pIn,then prase function will prase data in buffer and excute command
/// @param c 
void VC_Uart_Isr(uint8_t c)
{

	vc_uart_rec.buf[vc_uart_rec.pIn++] = c;

}

/// @brief voice chip uart init,if use uart0,just set tx/rx pin and baudrate,then init uart,also need to init recive buffer and prase step
/// @param  none
/// @return  1:init success, 0:init fail
int  VC_Uart_Init(void)
{

    log_info("VC UART Init");
    
	Uart_Slave_Init(VC_Uart_Isr);
    vc_uart_rec.pIn =0;
    vc_uart_rec.pOut=0;
    CommandStep =0x00;


    return 1;

}

 
/// @brief  use baozhixin protocol,sofa+sofb+0x02+command+(command+0x02)+0xA5,command is 1 byte,so total 6 bytes at least
/// @param   none
/// @return  play file index,if prase command is play command and command value is file index,otherwise return 0
void PraseUartData(void)    
{

     uint8_t c1,c2;

		  //get buf data len to parse
		uint8_t dataLen = vc_uart_rec.pIn - vc_uart_rec.pOut ;

		//step0, find sofa
		if(CommandStep == 0x00 )    // find sofa
		{

				while(dataLen--)
				{
						if(vc_uart_rec.buf[vc_uart_rec.pOut++] == SOFA)
						{

							 CommandStep = 0x01;

							 break;
						}
				}
	  	}

			//step1, find next flag sofb
		if(CommandStep == 0x01 )  //find sofb
		{

				if(dataLen > 0)
				{
					if(vc_uart_rec.buf[vc_uart_rec.pOut++] == SOFB)
					{

						 CommandStep = 0x02;
						 dataLen -- ;
					}
					else
					{
						 CommandStep = 0x00;    //only find sofa,not find sofb at next byte ,so reset it
					}
				}
		}


		//step2, find 0x02
		if(CommandStep == 0x02)  //find 0x02
		{

				if(dataLen > 0)
				{
					if(vc_uart_rec.buf[vc_uart_rec.pOut++] == 0x02)
					{

						 CommandStep = 0x03;
						 dataLen -- ;
					}
					else
					{
						 CommandStep = 0x00;    //only find sofa,not find sofb at next byte ,so reset it
					}
				}
		}

		if(CommandStep == 0x03)  //find 4 bytes
		{
			if(dataLen >= 3)
			{
				  	 CurCommand =   vc_uart_rec.buf[vc_uart_rec.pOut++];
				  	 c1 = vc_uart_rec.buf[vc_uart_rec.pOut++];
				  	 c2 = vc_uart_rec.buf[vc_uart_rec.pOut++];

				  	 if((c1 == (CurCommand + 0x02))&&( c2 == 0xA5) )
				  	 {

                        if( CurCommand >0 )    //excute play command
                        {
                          
                            post_msg(3, MSG_PLAY_FILE1,(CurCommand>>8)&0xff,CurCommand&0xff);  //文件索引从1开始，0表示不播放
                           // log_info("Play File Index:%x",CurCommand);

            
                            
                        }
            
                       
				  	 }

					 CommandStep = 0x00;
			}
        }
        
   
}


/// @brief VC UART slave interface,include init and prase data function,so need to implement these two function and assign to interface struct,then can use this interface to call these two function in main loop or other place
const vc_interface_t vc_uart_slave_interface = 
{
    .init = VC_Uart_Init,
    .prase_data = PraseUartData,
};

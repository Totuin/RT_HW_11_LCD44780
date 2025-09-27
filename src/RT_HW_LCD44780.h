//===================================================================================================
// 							   			LCD44780 for real time
// Output to multiple LCDs of type LCD44780 variables String, char, int16_t, float to display.
// Supports i2c(bit4),i2c(bit8),SPI(bit4),SPN(bit3),BUS4(7pins),BUS8(11pins) interfaces;
//---------------------------------------------------------------------------------------------------
//   1.If the length (len) of the displayed message is given, then the output is carried 
//     out within the specified length or until the end of the line.
//   2.If len=0, then the output is carried out to the end of the lines.
//   3.The message can be formatted (alig) within the specified length left ('L'), centered ('C'), right ('R').
//     This adds spaces to the message or cuts it off. 
//   4.If alig='N' (or other distinct character except 'L','C','R'), no formatting is performed. 
//     It should be borne in mind that a shorter message will not overwrite the previous longer message. 
//	 Therefore, it is recommended to explicitly set the formatting type or use the default formatting, 
//	 which in the library is 'L' (left).
//   5.There is a function to output a flickering character to the specified address.
//	 
//
//  Libraries are developed taking into account the peculiarities of use in the FLProg visual programming system.
//-------------------------------------------------------------------------------------------------
//  ecoins@mail.ru 29.09.2019г.
//  update         10.06.2023г.  
//  update         11.07.2024г. 
//-------------------------------------------------------------------------------------------------
#ifndef RT_HW_LCD44780_h
#define RT_HW_LCD44780_h
#define RT_HW_LCD44780_VER 		 15							//--Library version number;
#include "RT_HW_BASE.h"										//--Connecting the base library;
#include "EXT_000_STRUCT_DEFINE/LCD44780_10_struct_defined.hpp"	//--Struct defined,enum,const in PROGMEM;
//--------------------------------------------------------------------------------------------------
  #define RT_HW_LCD44780_PERMIT_BUS8		//--Разрешение работы с шиной BUS8;
  #define RT_HW_LCD44780_PERMIT_BUS4		//--Разрешение работы с шиной BUS4;
  #define RT_HW_LCD44780_PERMIT_CHIPx2		//--Разрешение работы с двумя чипами;
  #define RT_HW_LCD44780_PERMIT_I2C8		//--Разрешение работы с шиной i2c 8-bit;
  #define RT_HW_LCD44780_PERMIT_I2C16		//--Разрешение работы с шиной i2c 16-bit;
//#define RT_HW_LCD44780_PERMIT_SPI			//--Разрешение работы с шиной SPI;
//#define RT_HW_LCD44780_PERMIT_SPN			//--Разрешение работы с шиной SPN(программный SPI);
//#define RT_HW_LCD44780_PERMIT_UART		//--Разрешение работы с шиной UART;    
//-------------------------------------------------------------------------------------------------
//#define RT_HW_LCD44780_DEBUG
//-------------------------------------------------------------------------------------------------
#if defined(RT_HW_LCD44780_DEBUG)
  #include "RT_HW_CONSOLE.h"
#endif
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                     			CONTROL CLASS LCD
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class RT_HW_LCD44780{
public:
//-------1.0.Object creation and constructor-------------------------------------------------------
RT_HW_LCD44780_HIVE 			hive;						//--General data for the work of the library;
RT_HW_LCD44780_DEVICE_ID *ptr[RT_HW_LCD44780_MAX_DEVICE+1];	//--Array of pointers to data objects RT_HW_LCD44780_DEVICE_ID;				
RT_HW_LCD44780_DEVICE_ID  	 	zN;							//--Data to copy to non-initialized pointers;
RT_HW_LCD44780();											//--Constructor;
uint8_t enableLCD=1;										//--Разрешение работы библиотеки LCD;
//--------------------------------------------------------------------------------------------------
#include "EXT_010_FUNC_DIRECT/LCD44780_10_funcDevice.hpp"	//--API finctions direct   LCD;
#include "EXT_010_FUNC_DIRECT/LCD44780_20_funcInitBus.hpp"	//--API finctions init bus LCD;
#include "EXT_010_FUNC_DIRECT/LCD44780_30_funcWrite.hpp"	//--API finctions write to LCD;	
#include "EXT_010_FUNC_DIRECT/LCD44780_50_funcUtilitues.hpp"//--API finctions write to LCD;	
//--------------------------------------------------------------------------------------------------
#include "EXT_020_FUNC_SEND/LCD44780_11_func_BUS4.hpp"		//--API finctions for send BUS4;
#include "EXT_020_FUNC_SEND/LCD44780_12_func_BUS8.hpp"		//--API finctions for send BUS8;
#include "EXT_020_FUNC_SEND/LCD44780_20_func_i2c.hpp"		//--API finctions for send i2c8,i2c16;
#include "EXT_020_FUNC_SEND/LCD44780_21_func_i2c8.hpp"		//--API finctions for send i2c8;
#include "EXT_020_FUNC_SEND/LCD44780_22_func_i2c16.hpp"		//--API finctions for send i2c16;
#include "EXT_020_FUNC_SEND/LCD44780_31_func_SPI.hpp"		//--API finctions for send SPI;
#include "EXT_020_FUNC_SEND/LCD44780_32_func_SPN.hpp"		//--API finctions for send SPN;
#include "EXT_020_FUNC_SEND/LCD44780_41_func_UART.hpp"		//--API finctions for send SPN;
//--------------------------------------------------------------------------------------------------
#include "EXT_500_FUNC_DEBUG/LCD44780_10_funcDebug.hpp"		//--API finctions for debug;
//=================================================================================================
//									1.direct LCD
//=================================================================================================
void direct(RT_HW_LCD44780_DEVICE_ID &id){
if(!enableLCD){return;}													//--Блокировка работы LCD;
generatorDevice(id);
//-------------------------------------------------------------------------------------------------
//									1.0.Waiting custom parameters device
//-------------------------------------------------------------------------------------------------
if(id.dir==0) {
//------------------------------------------
clearDeviceID(id);														//--Clearing settings;
id.genState=2; 															//--Stop (reset) clock generators of external blocks;
if(id.custom==0) {return;}												//--Waiting custom device;
#ifdef RT_HW_LCD44780_DEBUG
  if(!RT_HW_console.getRun()){return;};
#endif
//-------------------------Selecting a free number (1-15) of the index-----------------------------
if(hive.qnt>15)						  {id.codeErr=30; id.dir=5; return;}//--Exit by exceeding the maximum number of configured devices;
if(hive.qnt>RT_HW_LCD44780_MAX_DEVICE){id.codeErr=31; id.dir=5; return;}//--Exit by exceeding the maximum number of allowed    devices;
id.num=setFistFreeDevice(id,hive.set,RT_HW_LCD44780_MAX_DEVICE);		//--Setting       number  device;
if(id.num==0) 					      {id.codeErr=32; id.dir=5; return;}//--Exit if   all numbers are occupied;							
if(id.num>RT_HW_LCD44780_MAX_DEVICE)  {id.codeErr=33; id.dir=5; return;}//--Exit by exceeding the maximum number of allowed    devices;
hive.qnt++;																//--Increment the number  of busy devices;
ptr[id.num]=&id;														//--Setting pointer ID device; 
//-------------------------------------------------------------------------------------------------
id.chip=1; if((id.cols==40) && (id.rows==4)){id.chip=2;} 				//--Установка кооличества чипов в LCD(в LCD 40x4 два чипа);
id.dir=200; id.sizeDelay=500; id.pointDelay=10;							//--Переход на dir=10 через задержку  100мс;
} 						
//-------------------------------------------------------------------------------------------------
//									1.10.Begin init device
//-------------------------------------------------------------------------------------------------
if(id.dir==10){
id.genState=2;															//--Stop (reset) clock generators of external blocks;
clearDevice(id);   id.step=0; id.dir=20;								//--Clearing settings and go to continuation;
}
//-------------------------------------------------------------------------------------------------
//									1.20.Init device(bus,adr,cs,pins)
//-------------------------------------------------------------------------------------------------
if(id.dir==20){
xxxInitDevice(id);	if(!id.link){return;}								//--Initting device;
if(id.status!=1){id.dir=200; id.pointDelay=10; id.sizeDelay=1000; return;}//--If 
id.cnt=id.cntErr=id.stepInit=0;	
if((id.mi=='I') || (id.mi=='i')) {id.dir=30;} 
else                             {id.dir=50;}
}
//-------------------------------------------------------------------------------------------------
//									1.30.Find address device (for i2c)
//-------------------------------------------------------------------------------------------------
if(id.dir==30) {
i2cFindArr(id); if(!id.link){return;}
//-------------------------------------------------------------------------------------------------
if(id.codeErr){
id.cnt=0; id.cntErr++;
if(id.cntErr<=3){id.pointDelay=id.dir; id.dir=200; id.sizeDelay=100+(250*id.cntErr);	return;}	
if(id.cntErr==3){id.pointDelay=id.dir; id.dir=200; id.sizeDelay=2000; 					return;}
				 id.pointDelay=10;     id.dir=200; id.sizeDelay=1000;  			  		return;}
//-------------------------------------------------------------------------------------------------
id.cnt++; id.cntErr=0;	
if(id.cnt<8){    id.pointDelay=id.dir; id.dir=200; id.sizeDelay=20; 					return;}
//-------------------------------------------------------------------------------------------------					
id.dir=50;
}
//-------------------------------------------------------------------------------------------------
//									1.50.Init bus LCD
//-------------------------------------------------------------------------------------------------
if(id.dir==50){
initBusLcd(id);
if(id.err)    {id.dir=200; id.sizeDelay=1000; id.pointDelay=10; return;} 
if(!id.action){id.dir=60;}
//printTest(id,50,"initBus->");
}
//-------------------------------------------------------------------------------------------------
//									1.60.Permit output LCD
//-------------------------------------------------------------------------------------------------
if(id.dir==60){
if(!id.extEN){return;}													//--Waiting for permission from external EN flag;
id.busy=0; id.genState=0;	
id.dir=90;
}
//-------------------------------------------------------------------------------------------------
//									1.90.Main control loop
//-------------------------------------------------------------------------------------------------
if(id.dir==90){												
if(id.codeErr) {id.genState=2;  				id.dir=10; return;}	//--;
if(!id.extEN)  {id.genState=2; directClear(id); id.dir=60; return;}	//--Restart when device is turned off(EN=0);
if(id.agoReset!=id.extReset){id.agoReset=id.extReset; 									//--Restart on login reset(event);
             if(id.agoReset){id.genState=2;    	id.dir=10; return;}} 	//                            ....
if(id.runReset){id.genState=2; 				    id.dir=10; return;} 	//--Restart on restart timeout(period=0->restart disabled); 
if(id.runButton){uint8_t arr[2]; RT_HW_Base.i2cReadArr(id.dvI,arr,2); if(id.dvI.codeErr==0){ id.button =(arr[1]>>3) ^ 0x1F;}}
return;}
//-------------------------------------------------------------------------------------------------
//									1.200.Fixed Delay
//-------------------------------------------------------------------------------------------------
if(id.dir==200){if(!RT_HW_Base.timeDelay(id.startDelay,id.workDelay,id.sizeDelay)){return;} id.dir=id.pointDelay; return;} 
//-------------------------------------------------------------------------------------------------
//									1.210.Stub for error handling when assigning a device number
//-------------------------------------------------------------------------------------------------
if(id.dir==5){return;}
};

//=================================================================================================
//									2.Clearing the lcd control vector (for the iniDeviceID function)
//=================================================================================================
void clearDevice(RT_HW_LCD44780_DEVICE_ID &id){
id.meanderTick =id.meanderSec =id.meanderMin =1;	
id.cntTickSec=id.cntSecMin=id.cntReboot=id.cntWatchDogBusy=0;//--Clearing counters;
id.busy=1; 
id.runReboot=id.readyDevice=id.runReset=id.codeErr=id.cnt=id.cntErr=0;
//-------------------------------------------------------------------------------------------------
id.agoEN=0; id.extEN=1;				//--Flags for parameter EN;
id.extLight=1;						//--Flags for parameter Light;
id.agoClear=id.extClear=0;			//--Flags for parameter Clear;
id.agoReset=id.extReset=0;			//--Flags for parameter Reboot;	
id.buff16=id.index=id.stepInit=0; 	//--Clearing registers;
for(id.arrIdx=0; id.arrIdx < RT_HW_LCD44780_MAX_COLS; id.arrIdx++){id.arrData[id.arrIdx]=RT_HW_LCD44780_CODE_BLANK;} //--Clearing array Data;
id.cnt=id.cntErr=0;
};

//=================================================================================================
//									3.2.Sending to LCD via interface
//=================================================================================================
//									1.1.Send data/instructions to LCD
// 1.code: =T sending tetrad(4 bit); =I sending instuction(byte); =D sending data(byte);
// 2.time: delay time after sending the command (default=0). Typically >0 when sending instructions; 
//================================================================================================= 
uint8_t getButton(uint8_t num){
	if(!checkNum(num)) {return 0;} 
	return ptr[num]->button;}
uint8_t getButton(uint8_t num, uint8_t numButton) {
	if(!checkNum(num)) {return 0;}
	if(!numButton)     {return 0;}
	return bitRead(ptr[num]->button,numButton-1);
};


//=================================================================================================
//									6.2.Sending to LCD via interface
//=================================================================================================
//									1.1.Send data/instructions to LCD
// 1.code: =T sending tetrad(4 bit); =I sending instuction(byte); =D sending data(byte);
// 2.time: delay time after sending the command (default=0). Typically >0 when sending instructions; 
//================================================================================================= 
uint8_t deviceSend(uint8_t num, uint8_t curChip, uint8_t var, char code, uint16_t time=0){
if(!checkNum(num)) {ptr[num]->codeErr=0; ptr[num]->link=1; return 1;}
ptr[num]->link=0;
dvSendPrepare(num,curChip,var,code);
//-------------------------------------------------------------------------------------------------
if(ptr[num]->mi=='I') {dvSendI2C8 (num);}
if(ptr[num]->mi=='i') {dvSendI2C16(num);}
if(ptr[num]->mi=='S') {dvSendSPI (num);}
if(ptr[num]->mi=='N') {dvSendSPN (num);}
if(ptr[num]->mi=='4') {dvSendBUS4(num);}
if(ptr[num]->mi=='8') {dvSendBUS8(num);}
if(!ptr[num]->link)   {return 0;}
//-------------------------------------------------------------------------------------------------
if(time>0){delayMicroseconds(time);}
return 1;};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//									7.Device Link Functions.
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
//									7.1.Preparing the output variable for sending
//
//=================================================================================================
void    dvSendPrepare(uint8_t num, uint8_t curChip, uint8_t var, char code){
//-------------------------------------------------------------------------------------------------
ptr[num]->chipSend=curChip;
ptr[num]->varSend=var;
ptr[num]->codeSend=code; 
//-------------------------------------------------------------------------------------------------
if(ptr[num]->codeSend=='D'){ptr[num]->cmdSend=1;} else{ptr[num]->cmdSend=0;}	//--Saving cmd;
//-------------------------------------------------------------------------------------------------
if(ptr[num]->chipSend==1)  {ptr[num]->pinSend=RT_HW_LCD44780_BIT_E;} 	//--E bit number selection for Lcd with single chip;
else 		               {ptr[num]->pinSend=RT_HW_LCD44780_BIT_RW;}	//--E bit number selection for Lcd with two chip;
//------------------------------------------------------------------------------------------------- 
ptr[num]->bffSend=ptr[num]->varSend & 0xf0; 							//--Preparing bits 7-4 for writing to Lcd;	
//-------------------------------------------------------------------------------------------------
if(ptr[num]->codeSend!='T'){
bitWrite(ptr[num]->bffSend,RT_HW_LCD44780_BIT_RS, ptr[num]->cmdSend);	//--Setting bit RS;
bitWrite(ptr[num]->bffSend,RT_HW_LCD44780_BIT_ON, ptr[num]->extLight);	//--Setting bit Led;	
bitSet  (ptr[num]->bffSend,ptr[num]->pinSend);    ptr[num]->arrSend[0]=ptr[num]->bffSend; //--Write a byte with the E=1 for the corresponding chip;
bitClear(ptr[num]->bffSend,ptr[num]->pinSend);    ptr[num]->arrSend[1]=ptr[num]->bffSend;}//--Write a byte with the E=0 for the corresponding chip;
//-------------------------------------------------------------------------------------------------
ptr[num]->bffSend=ptr[num]->varSend << 4;								//--Preparing bits 3-0 for writing to Lcd;		
//--------------------------------------------------------------------------------------------------
bitWrite(ptr[num]->bffSend,RT_HW_LCD44780_BIT_RS, ptr[num]->cmdSend);	//--Setting bit RS;
bitWrite(ptr[num]->bffSend,RT_HW_LCD44780_BIT_ON, ptr[num]->extLight);	//--Setting bit Led;	
bitSet  (ptr[num]->bffSend,ptr[num]->pinSend);    ptr[num]->arrSend[2]=ptr[num]->bffSend; //--Write a byte with the E=1 for the corresponding chip;
bitClear(ptr[num]->bffSend,ptr[num]->pinSend);    ptr[num]->arrSend[3]=ptr[num]->bffSend; //--Write a byte with the E=0 for the corresponding chip;
};
//=================================================================================================




//=================================================================================================
//									7.2.Init Device.
//=================================================================================================
void xxxInitDevice(RT_HW_LCD44780_DEVICE_ID &id){
if(id.mi=='I'){RT_HW_Base.i2cInitDevice(id.dvI); id.custom=id.dvI.custom; id.codeErr=id.dvI.codeErr; id.status=id.dvI.status; id.link=id.dvI.link; return;}
if(id.mi=='i'){RT_HW_Base.i2cInitDevice(id.dvI); id.custom=id.dvI.custom; id.codeErr=id.dvI.codeErr; id.status=id.dvI.status; id.link=id.dvI.link; return;}
if(id.mi=='S'){RT_HW_Base.spiInitDevice(id.dvS); id.custom=id.dvI.custom; id.codeErr=id.dvI.codeErr; id.status=id.dvI.status; id.link=id.dvI.link; return;}
if(id.mi=='N'){RT_HW_Base.spnInitDevice(id.dvN); id.custom=id.dvI.custom; id.codeErr=id.dvI.codeErr; id.status=id.dvI.status; id.link=id.dvI.link; return;}
if(id.mi=='4'){           bs4InitDevice(id.num);	return;}
if(id.mi=='8'){           bs8InitDevice(id.num);	return;}
};										 
//=================================================================================================
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
};//==============  End of class ==================================================================
extern RT_HW_LCD44780 RT_HW_lcd44780; 						//--Creating an LCD type object
#endif
//=================================================================================================
//=================================================================================================

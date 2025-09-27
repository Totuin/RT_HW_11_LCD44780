//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//									Function for device BUS4
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if !defined(RT_HW_LCD44780_PERMIT_BUS4)
//=================================================================================================
void setParam8(RT_HW_LCD44780_DEVICE_ID &id, uint8_t pRS, uint8_t pRW, uint8_t pE, 
											 uint8_t pD4, uint8_t pD5, uint8_t pD6, uint8_t pD7){
(void)id; (void)pRS; (void)pRW; (void)pE; 
(void)pD4; (void)pD5; (void)pD6; (void)pD7;
id.custom=0;
}											
//=================================================================================================
void bs4InitDevice(uint8_t num){(void)num;}
//=================================================================================================
void dvSendBUS4(uint8_t num)   {(void)num;}
//=================================================================================================


#else
//=================================================================================================
//									1.Setting parameters for pins,bus4.
//=================================================================================================
void setParam4(RT_HW_LCD44780_DEVICE_ID &id, uint8_t pRS, uint8_t pRW, uint8_t pE, uint8_t pD4,  uint8_t pD5, uint8_t pD6, uint8_t pD7){
  if(id.dvL.custom){return;}
  id.mi='4';
  for(id.idx=0;  id.idx<11;     id.idx++){id.dvL.pin[id.idx]=255;}
  id.dvL.pin[0]=pRS; id.dvL.pin[1]=pRW; id.dvL.pin[2]=pE;
  id.dvL.pin[7]=pD4; id.dvL.pin[8]=pD5; id.dvL.pin[9]=pD6; id.dvL.pin[10]=pD7;
//-------------------------------------------------------------------------------------------------
  id.dvL.custom=1;
  id.custom=1;
};
//=================================================================================================
//				  				 	2.Init Bus4
//=================================================================================================
void bs4InitDevice(uint8_t num){
  if(!num)					 {return;}
  if(ptr[num]->dvL.custom==0){return;};  
  if(ptr[num]->dvL.codeErr)  {return;}; 
  
  ptr[num]->dvL.link=0;
  ptr[num]->dvL.status=0; 
//-------------------------------------------------------------------------------------------------
for(ptr[num]->dvL.idx=0; ptr[num]->dvL.idx<11; ptr[num]->dvL.idx++)
{
   if((ptr[num]->dvL.idx<=2) || (ptr[num]->dvL.idx>=7))
   {
	if(!RT_HW_Base.checkPinPGM(RT_HW_PGM_PIN_DOT_ID,ptr[num]->dvL.pin[ptr[num]->dvL.idx]))
	{
	 ptr[num]->dvL.codeErr=50+ptr[num]->dvL.idx;  
	 if((ptr[num]->dvL.idx==1) && (ptr[num]->dvL.pin[1]==255)){ptr[num]->dvL.codeErr=0;}
	}
	if(!ptr[num]->dvL.codeErr)
	{
	  if(ptr[num]->dvL.pin[ptr[num]->dvL.idx]!=255)
	  {
	   pinMode(ptr[num]->dvL.pin[ptr[num]->dvL.idx],OUTPUT);	   
	  }
    }
   }
}
//-------------------------------------------------------------------------------------------------
if(!ptr[num]->dvL.codeErr){ptr[num]->dvL.custom=1; ptr[num]->dvL.link=1; ptr[num]->dvL.status=1;}	//--Setting output parameters;
else		              {ptr[num]->dvL.custom=1; ptr[num]->dvL.link=0; ptr[num]->dvL.status=0;}
//------------------------------------------------------------------------------------------------- 
ptr[num]->custom =ptr[num]->dvL.custom;
ptr[num]->link   =ptr[num]->dvL.link;
ptr[num]->status =ptr[num]->dvL.status;
ptr[num]->codeErr=ptr[num]->dvL.codeErr;
//-------------------------------------------------------------------------------------------------
};
//=================================================================================================
//									2.Sending to LCD via BUS4 (37mcs)
//=================================================================================================
void  dvSendBUS4(uint8_t num){  
delayMicroseconds(30);
//--------------------------------------------------------------------------------------------------
if(ptr[num]->chipSend==1)   	{ptr[num]->dvL.pinSend = ptr[num]->dvL.pin[2];} //--Установка пина управления для первого чипа LCD;
else                        	{ptr[num]->dvL.pinSend = ptr[num]->dvL.pin[1];} //--Установка пина управления для второго чипа LCD; 
if(ptr[num]->dvL.pinSend==255)	{ptr[num]->link=1; return;} //--Выход, если пин управления не определен;
//--------------------------------------------------------------------------------------------------
if(ptr[num]->codeSend=='D')		{digitalWrite(ptr[num]->dvL.pin[0],1);}		//--Write to pin RS;					
else 							{digitalWrite(ptr[num]->dvL.pin[0],0);}
//--------------------------------------------------------------------------------------------------
if(ptr[num]->codeSend!='T')
{
	for(ptr[num]->dvL.idx=0; ptr[num]->dvL.idx<=3; ptr[num]->dvL.idx++){
	            digitalWrite(ptr[num]->dvL.pin[ptr[num]->dvL.idx+7], bitRead(ptr[num]->varSend,ptr[num]->dvL.idx+4));}
//-----------------------------------------------
	delayMicroseconds(2); digitalWrite(ptr[num]->dvL.pinSend,1);	
	delayMicroseconds(2); digitalWrite(ptr[num]->dvL.pinSend,0); 
}	
//--------------------------------------------------------------------------------------------------
	for(ptr[num]->dvL.idx=0; ptr[num]->dvL.idx<=3; ptr[num]->dvL.idx++){
	            digitalWrite(ptr[num]->dvL.pin[ptr[num]->dvL.idx+7], bitRead(ptr[num]->varSend,ptr[num]->dvL.idx));}
//-----------------------------------------------	
	delayMicroseconds(2); digitalWrite(ptr[num]->dvL.pinSend,1);
	delayMicroseconds(2); digitalWrite(ptr[num]->dvL.pinSend,0); 
//--------------------------------------------------------------------------------------------------	
	for(ptr[num]->dvL.idx=0; ptr[num]->dvL.idx<=3; ptr[num]->dvL.idx++){
	            digitalWrite(ptr[num]->dvL.pin[ptr[num]->dvL.idx+7],1);}
//-------------------------------------------------------------------------------------------------
ptr[num]->codeErr=ptr[num]->dvL.codeErr; 
ptr[num]->link   =ptr[num]->dvL.link;
};
//=================================================================================================
#endif
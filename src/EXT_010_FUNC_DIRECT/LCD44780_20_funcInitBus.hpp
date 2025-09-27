//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//									LCD INIT Functions.
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//=================================================================================================
//				  					5.1.Init bus LCD
//=================================================================================================

void initBusLcd(RT_HW_LCD44780_DEVICE_ID &id){
if((id.chip==1) && ( (id.mi=='I') || (id.mi=='4') || (id.mi=='S') || (id.mi=='N')))	{initBusLcd_bit4(id);} 
if((id.chip==2) && ( (id.mi=='I') || (id.mi=='4') || (id.mi=='S') || (id.mi=='N')))	{initBusLcd_bit4_twoChip(id);} 	
if((id.chip==1) && ( (id.mi=='i') || (id.mi=='8') ))                               	{initBusLcd_bit8(id);} 
if((id.chip==2) && ( (id.mi=='i') || (id.mi=='8') ))								{initBusLcd_bit8_twoChip(id);} 	
};

/*

void initBusLcd(RT_HW_LCD44780_DEVICE_ID &id){
//-------------------------------------------------------------------------------------------------
//									5.1.0.Select depth bit bus
//-------------------------------------------------------------------------------------------------
if(id.stepInit==0){
id.action=1;    id.err=0;
id.index=0;     id.stepInit=20;			//--Step to initialize a 4-bit bus;
if(id.mi=='8') {id.stepInit=50;}		//--Step to initialize a 8-bit bus; 
}	
//-------------------------------------------------------------------------------------------------
//									5.1.20. BUS=4, chip number=1;
//-------------------------------------------------------------------------------------------------
if(id.stepInit==20){ 
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3));	
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+2))*100;
id.stepInit=21;}
//-------------------------------------------------------------------------------------------------
if(id.stepInit==21){ 
deviceSend(id.num,1,id.varSend,id.codeSend,id.timeSend);			//--Send to chip=1; 					
if(!id.link)             								{return;}	//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}	//--Exit by error;
if(++id.index<14) 		  		     	{id.stepInit=20; return;}	//--Serial transmission 13 values; 
//-------------------------------------------------------------------------------------------------
if(id.chip!=2){id.index=0; id.action=0;  id.stepInit=0;  return;}	//--Exit if LCD with one chips;
               id.index=0; 				 id.stepInit=30; return;};	//--Continuation if LCD with two chips;
//-------------------------------------------------------------------------------------------------
//									5.1.30. BUS=4, chip number=2;
//-------------------------------------------------------------------------------------------------
if(id.stepInit==30){	
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3));
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+2))*100;
id.stepInit=31;}
//-------------------------------------------------------------------------------------------------
if(id.stepInit==31){ 
deviceSend(id.num,2,id.varSend,id.codeSend,id.timeSend);			    //--Send to chip=1; 					
if(!id.link)             								{return;}		//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}		//--Exit by error;
if(++id.index<14) 						{id.stepInit=30; return;}		//--Serial transmission 13 values; 
//-------------------------------------------------------------------------------------------------
			   id.index=0; id.action=0; id.stepInit=0; 	 return;}		//--Exit if LCD with two chips;
//-------------------------------------------------------------------------------------------------
//									5.1.50. BUS=8, chip number=1;
//-------------------------------------------------------------------------------------------------
if(id.stepInit==50){ 
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3));	
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+2))*100;
id.stepInit=51;}
//-------------------------------------------------------------------------------------------------
if(id.stepInit==51){ 
deviceSend(id.num,1,id.varSend,id.codeSend,id.timeSend);			//--Send to chip=1; 					
if(!id.link)             								{return;}		//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}		//--Exit by error;
if(++id.index<10) 					 	{id.stepInit=50; return;}		//--Serial transmission 13 values; 
//-------------------------------------------------------------------------------------------------
if(id.chip!=2){id.index=0; id.action=0;	 id.stepInit=0;	 return;}		//--Exit if LCD with one chips;
               id.index=0; 				 id.stepInit=60; return;};		//--Continuation if LCD with two chips;
//-------------------------------------------------------------------------------------------------
//									5.1.60. BUS=8, chip number=8;
//-------------------------------------------------------------------------------------------------
if(id.stepInit==60){	
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3));	
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+2))*100;
id.step=61;}
//-------------------------------------------------------------------------------------------------
if(id.step==61){ 
deviceSend(id.num,2,id.varSend,id.codeSend,id.timeSend);			//--Send to chip=1; 					
if(!id.link)             								{return;}		//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}		//--Exit by error;
if(++id.index<10) 					   {id.stepInit=60;  return;}		//--Serial transmission 13 values; 
//-------------------------------------------------------------------------------------------------
			   id.index=0; id.action=0;	id.stepInit=0;   return;}		//--Exit if LCD with two chips;
//-------------------------------------------------------------------------------------------------
};
*/

//=================================================================================================
//				  					6.Инициализация шины LCD 4 bit кроме дисплея 20x4 
//=================================================================================================
void initBusLcd_bit4(RT_HW_LCD44780_DEVICE_ID &id){
//-------------------------------------------------------------------------------------------------
if(id.stepInit==0){
id.action=1;    id.err=0;
id.index=0;     id.stepInit=20;	
}	
//-------------------------------------------------------------------------------------------------
if(id.stepInit==20){ 
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3));	
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+2))*100;
id.stepInit=21;}
//-------------------------------------------------------------------------------------------------
if(id.stepInit==21){ 
deviceSend(id.num,1,id.varSend,id.codeSend,id.timeSend);			//--Send to chip=1; 					
if(!id.link)             								{return;}	//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}	//--Exit by error;
if(++id.index<14) 		  		     	{id.stepInit=20; return;}	//--Serial transmission 13 values; 
//-------------------------------------------------------------------------------------------------
			   id.index=0; id.action=0; id.stepInit=0; 	 return;}	//--Завершение инициализации;
};

//=================================================================================================
//				  					7.Инициализация шины LCD 8 bit кроме дисплея 20x4 
//=================================================================================================
void initBusLcd_bit8(RT_HW_LCD44780_DEVICE_ID &id){
//-------------------------------------------------------------------------------------------------
if(id.stepInit==0){
id.action=1;    id.err=0;
id.index=0;     id.stepInit=50;
}	
//-------------------------------------------------------------------------------------------------
if(id.stepInit==50){ 
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3));	
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+2))*100;
id.stepInit=51;}
//-------------------------------------------------------------------------------------------------
if(id.stepInit==51){ 
deviceSend(id.num,1,id.varSend,id.codeSend,id.timeSend);			//--Send to chip=1; 					
if(!id.link)             								{return;}	//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}	//--Exit by error;
if(++id.index<10) 					 	{id.stepInit=50; return;}	//--Serial transmission 13 values; 
			   id.index=0; id.action=0;	id.stepInit=0;   return;}	//--Exit if LCD with two chips;
};

//=================================================================================================
//				  					8.Инициализация шины LCD 4 bit для дисплея двумя чипами (40x4) 
//=================================================================================================
void initBusLcd_bit4_twoChip(RT_HW_LCD44780_DEVICE_ID &id){
//-------------------------------------------------------------------------------------------------
if(id.stepInit==0){
id.action=1;    id.err=0;
id.index=0;     id.stepInit=20;	
}	
//-------------------------------------------------------------------------------------------------
//								    8.1.Chip 1
//-------------------------------------------------------------------------------------------------
if(id.stepInit==20){ 
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3));	
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+2))*100;
id.stepInit=21;}
//-------------------------------------------------------------------------------------------------
if(id.stepInit==21){ 
deviceSend(id.num,1,id.varSend,id.codeSend,id.timeSend);			//--Send to chip=1; 					
if(!id.link)             								{return;}	//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}	//--Exit by error;
if(++id.index<14) 		  		     	{id.stepInit=20; return;}	//--Serial transmission 13 values; 
//-------------------------------------------------------------------------------------------------
if(id.chip!=2){id.index=0; id.action=0;  id.stepInit=0;  return;}	//--Exit if LCD with one chips;
               id.index=0; 				 id.stepInit=30; return;};	//--Продолжение на инициализацию второго чипа;
//-------------------------------------------------------------------------------------------------
//								    8.1.Chip 2
//-------------------------------------------------------------------------------------------------
if(id.stepInit==30){	
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3));
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS4+(id.index*3+2))*100;
id.stepInit=31;}
//-------------------------------------------------------------------------------------------------
if(id.stepInit==31){ 
deviceSend(id.num,2,id.varSend,id.codeSend,id.timeSend);			    //--Send to chip=1; 					
if(!id.link)             								{return;}		//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}		//--Exit by error;
if(++id.index<14) 						{id.stepInit=30; return;}		//--Serial transmission 13 values; 
//--------------------------------------------------------------------------------------------------
			   id.index=0; id.action=0;	id.stepInit=0;   return;}	//--Завершение настройки Lcd 4 bit для LCD сдвумя чипами;
//-------------------------------------------------------------------------------------------------
};

//=================================================================================================
//				  					9.Инициализация шины LCD 8 bit для дисплея двумя чипами (40x4) 
//=================================================================================================
void initBusLcd_bit8_twoChip(RT_HW_LCD44780_DEVICE_ID &id){
//-------------------------------------------------------------------------------------------------
//									5.1.0.Select depth bit bus
//-------------------------------------------------------------------------------------------------
if(id.stepInit==0){
id.action=1;    id.err=0;
id.index=0;     id.stepInit=50;	
}	
//-------------------------------------------------------------------------------------------------
//									5.1.50. BUS=8, chip number=1;
//-------------------------------------------------------------------------------------------------
if(id.stepInit==50){ 
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3));	
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+2))*100;
id.stepInit=51;}
//-------------------------------------------------------------------------------------------------
if(id.stepInit==51){ 
deviceSend(id.num,1,id.varSend,id.codeSend,id.timeSend);			//--Send to chip=1; 					
if(!id.link)             								{return;}	//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}	//--Exit by error;
if(++id.index<10) 					 	{id.stepInit=50; return;}	//--Serial transmission 13 values; 
//-------------------------------------------------------------------------------------------------
               id.index=0; 				 id.stepInit=60; return;};	//--Продолжение на инициализацию второго чипа;
//-------------------------------------------------------------------------------------------------
//									5.1.60. BUS=8, chip number=8;
//-------------------------------------------------------------------------------------------------
if(id.stepInit==60){	
id.varSend =      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3));	
id.codeSend=(char)pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+1));
id.timeSend=      pgm_read_byte(RT_HW_LCD44780_INIT_BUS8+(id.index*3+2))*100;
id.step=61;}
//-------------------------------------------------------------------------------------------------
if(id.step==61){ 
deviceSend(id.num,2,id.varSend,id.codeSend,id.timeSend);			//--Send to chip=1; 					
if(!id.link)             								{return;}		//--Waiting send;
if(id.codeErr){id.err=1; 							 	 return;}		//--Exit by error;
if(++id.index<10) 					   {id.stepInit=60;  return;}		//--Serial transmission 13 values; 
//-------------------------------------------------------------------------------------------------
			   id.index=0; id.action=0;	id.stepInit=0;   return;}		//--Exit if LCD with two chips;
//-------------------------------------------------------------------------------------------------
};
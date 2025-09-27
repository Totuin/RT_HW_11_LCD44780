//=================================================================================================
//									6.5.Sending to LCD via SPN
//=================================================================================================
#if !defined(RT_HW_LCD44780_PERMIT_SPN)
//=================================================================================================
void dvSendSPN(uint8_t num)   {(void)num;}
//=================================================================================================

#else
//=================================================================================================
void  dvSendSPN(uint8_t num){
if(ptr[num]->codeSend!='T'){RT_HW_Base.spnWrite(ptr[num]->dvN,ptr[num]->arrSend[0],1);
							RT_HW_Base.spnWrite(ptr[num]->dvN,ptr[num]->arrSend[1],1);
							RT_HW_Base.spnWrite(ptr[num]->dvN,ptr[num]->arrSend[2],1);
							RT_HW_Base.spnWrite(ptr[num]->dvN,ptr[num]->arrSend[3],1);}
else                       {RT_HW_Base.spnWrite(ptr[num]->dvN,ptr[num]->arrSend[2],1);
							RT_HW_Base.spnWrite(ptr[num]->dvN,ptr[num]->arrSend[3],1);} 
//-------------------------------------------------------------------------------------------------
ptr[num]->codeErr=ptr[num]->dvN.codeErr; 
ptr[num]->link   =ptr[num]->dvN.link;
};
//=================================================================================================
#endif
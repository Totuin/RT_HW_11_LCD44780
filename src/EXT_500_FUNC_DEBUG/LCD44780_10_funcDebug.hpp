

void printTest(RT_HW_LCD44780_DEVICE_ID &id, uint8_t dir=0, String head="+"){
(void)id; (void)dir; (void)head;
#ifdef RT_HW_LCD44780_DEBUG
	RT_HW_console.outVar(head);
	RT_HW_console.outTest(String(F("LCD dir")), dir,          ';','U');  
	RT_HW_console.outTest(String(F(" id.num")), id.num,       ';','U');   	
	RT_HW_console.outTest(String(F(" ***link")),id.link,      ';','U');
	RT_HW_console.outTest(String(F(" mi")),   (uint8_t)id.mi, ';','C');
	RT_HW_console.outTest(String(F(" extEN")),id.extEN,       ';');
	RT_HW_console.outTest(String(F(" dir")),    id.dir,       ';','U');
	RT_HW_console.outTest(String(F(" step")),   id.step,      ';','U');
    RT_HW_console.outTest(String(F(" point")),  id.pointDelay,';','U');	
    RT_HW_console.outTest(String(F(" delay")),  id.sizeDelay, ';','U');	
    RT_HW_console.outCR();	
#endif	
}
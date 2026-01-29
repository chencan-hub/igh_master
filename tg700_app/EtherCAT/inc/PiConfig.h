#ifndef _PI_CONFIG_H_
#define _PI_CONFIG_H_ 

void user_test1ms(void);
void user_test1s(void);
void PI_ConfigBuildMapping(PI_Configuration* Config, PI_ConfigMapping_t* mapping);
void PI_ConfigProcessData(PI_ConfigMapping_t* mapping);

#endif

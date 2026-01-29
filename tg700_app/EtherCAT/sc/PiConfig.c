#include "EtherCAT.h"
#include "PiConfig.h"


static uint16_t do_out = 0;
static uint16_t di_in = 0;

static uint8_t rtd_config = 0b11110000;
static uint16_t rtd_input = 0;

static uint8_t ai_config = 0b00010000;
static int16_t ai_input1 = 0;
static int16_t ai_input2 = 0;
static int16_t ai_input3 = 0;
static int16_t ai_input4 = 0;


static PI_PARAM_CONFIG(RtdConfig, "Box 1 (AU7 877-ECT22-H).Module 2 (AU7 831-7PC22-H).Type Config.ConfigData", &rtd_config,0, sizeof(uint8_t), PI_WRITE);
static PI_PARAM_CONFIG(RtdInputsCh1,	"Box 1 (AU7 877-ECT22-H).Module 2 (AU7 831-7PC22-H).Analog Inputs.Channel 1", &rtd_input,0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(DoOut, "Box 1 (AU7 877-ECT22-H).Module 4 (AU7 822-1BH22-H).Digital Outputs(Bit).Channel 1", &do_out, 0, sizeof(uint16_t), PI_WRITE);
static PI_PARAM_CONFIG(DiIn,  "Box 1 (AU7 877-ECT22-H).Module 3 (AU7 821-1MH22-H).Digital Inputs(Bit).Channel 1", &di_in, 0, sizeof(uint16_t), PI_READ);

static PI_PARAM_CONFIG(AiConfig, "Box 1 (AU7 877-ECT22-H).Module 5 (AU7 831-0HC22-H).Type Config.ConfigData", &ai_config, 0, sizeof(uint8_t), PI_WRITE);
static PI_PARAM_CONFIG(AiInput1, "Box 1 (AU7 877-ECT22-H).Module 5 (AU7 831-0HC22-H).Analog Inputs.Channel 1", &ai_input1, 0, sizeof(int16_t), PI_READ);
static PI_PARAM_CONFIG(AiInput2, "Box 1 (AU7 877-ECT22-H).Module 5 (AU7 831-0HC22-H).Analog Inputs.Channel 2", &ai_input2, 0, sizeof(int16_t), PI_READ);
static PI_PARAM_CONFIG(AiInput3, "Box 1 (AU7 877-ECT22-H).Module 5 (AU7 831-0HC22-H).Analog Inputs.Channel 3", &ai_input3, 0, sizeof(int16_t), PI_READ);
static PI_PARAM_CONFIG(AiInput4, "Box 1 (AU7 877-ECT22-H).Module 5 (AU7 831-0HC22-H).Analog Inputs.Channel 4", &ai_input4, 0, sizeof(int16_t), PI_READ);


//chan1 input
static int32_t hco_conter_value = 0;
static uint32_t hco_latch_value = 0;
static uint8_t  hco_chan1_status = 0;

//chan2 input
static uint32_t hco_freq_value = 0;
static uint8_t  hco_chan2_status = 0;

//chan1 output
static uint32_t hco_set_conter_value = 0;
static uint8_t hco_set_config1 = 0b00110010;
static int32_t hco_set_threshold0 = 1000;
static int32_t hco_set_threshold1 = 2000;

//chan2 output
static uint32_t hco_set_freq_dete_time = 10000;
static uint8_t hco_set_config2 = 0x00;


static PI_PARAM_CONFIG(HcoConterValue,	"Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH1 Inputs.Counter value CH1",&hco_conter_value,0,sizeof(int32_t),PI_READ);
static PI_PARAM_CONFIG(hcoLatchValue, 	"Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH1 Inputs.Latch value CH1",&hco_latch_value,0,sizeof(uint32_t),PI_READ);
static PI_PARAM_CONFIG(HcoChan1Status, "Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH1 Inputs.Status of Input A CH1",&hco_chan1_status,0,sizeof(uint8_t),PI_READ);
static PI_PARAM_CONFIG(HcoFrequency,	  "Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH2 Inputs.Frequency value CH2",&hco_freq_value,0,sizeof(uint32_t),PI_READ);
static PI_PARAM_CONFIG(HcoChan2Status, "Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH2 Inputs.Input1 CH2",&hco_chan2_status,0,sizeof(uint8_t),PI_READ);



static PI_PARAM_CONFIG(HcoSetConterValue,		"Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH1 Outputs.Set counter value CH1",&hco_set_conter_value, 0, sizeof(uint32_t), PI_WRITE);
static PI_PARAM_CONFIG(HcoSetConfig1,		   	"Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH1 Outputs.Config Data CH1",		&hco_set_config1, 0, sizeof(uint8_t), PI_WRITE);
static PI_PARAM_CONFIG(HcoSetThreshold0,		"Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH1 Outputs.Gate threshold0 CH1",	&hco_set_threshold0, 0, sizeof(uint32_t), PI_WRITE);
static PI_PARAM_CONFIG(HcoSetThreshold1,		"Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH1 Outputs.Gate threshold1 CH1",	&hco_set_threshold1, 0, sizeof(uint32_t), PI_WRITE);


static PI_PARAM_CONFIG(HcoSetfreqDeteTime,		"Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH2 Outputs.Frequency Detection Time CH2",	&hco_set_freq_dete_time,0,sizeof(uint32_t),PI_WRITE);
static PI_PARAM_CONFIG(HcoSetConfig2,			"Box 1 (AU7 877-ECT22-H).Module 1 (AU7 851-1HCF22-H).CH2 Outputs.Config Data CH2",				&hco_set_config2,0,sizeof(uint8_t),PI_WRITE);



static uint16_t canopen_output_1byte = 0;
static uint16_t canopen_output_2byte = 100;
static uint16_t canopen_output_3byte = 200;
static uint16_t canopen_output_4byte = 300;
static uint16_t canopen_output_5byte = 400;
static uint16_t canopen_output_6byte = 500;


static uint16_t canopen_input_1byte = 0;
static uint16_t canopen_input_2byte = 0;
static uint16_t canopen_input_3byte = 0;
static uint16_t canopen_input_4byte = 0;
static uint16_t canopen_input_5byte = 0;
static uint16_t canopen_input_6byte = 0;
static uint16_t canopen_input_7byte = 0;
static uint16_t canopen_input_8byte = 0;
static uint16_t canopen_input_9byte = 0;
static uint16_t canopen_input_10byte = 0;
static uint16_t canopen_input_11byte = 0;
static uint16_t canopen_input_12byte = 0;
static uint16_t canopen_input_13byte = 0;
static uint16_t canopen_input_14byte = 0;
static uint16_t canopen_input_15byte = 0;
static uint16_t canopen_input_16byte = 0;


static PI_PARAM_CONFIG(CanopenOut1byte, "Box 1 (R-OP0100A CANopen Master).Outputs.SI1 1 Output word",&canopen_output_1byte, 0, sizeof(uint16_t), PI_WRITE);
static PI_PARAM_CONFIG(CanopenOut2byte, "Box 1 (R-OP0100A CANopen Master).Outputs.SI3 1 Output word",&canopen_output_2byte, 0, sizeof(uint16_t), PI_WRITE);
static PI_PARAM_CONFIG(CanopenOut3byte, "Box 1 (R-OP0100A CANopen Master).Outputs.SI2 1 Output word",&canopen_output_3byte, 0, sizeof(uint16_t), PI_WRITE);
static PI_PARAM_CONFIG(CanopenOut4byte, "Box 1 (R-OP0100A CANopen Master).Outputs.SI4 1 Output word",&canopen_output_4byte, 0, sizeof(uint16_t), PI_WRITE);
static PI_PARAM_CONFIG(CanopenOut5byte, "Box 1 (R-OP0100A CANopen Master).Outputs.SI5 1 Output word",&canopen_output_5byte, 0, sizeof(uint16_t), PI_WRITE);


static PI_PARAM_CONFIG(CanopenIn1byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI1 1 Input word", &canopen_input_1byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn2byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI2 1 Input word", &canopen_input_2byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn3byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI3 1 Input word", &canopen_input_3byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn4byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI4 1 Input word", &canopen_input_4byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn5byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI5 1 Input word", &canopen_input_5byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn6byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI6 1 Input word", &canopen_input_6byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn7byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI7 1 Input word", &canopen_input_7byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn8byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI8 1 Input word", &canopen_input_8byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn9byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI9 1 Input word", &canopen_input_9byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn10byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI10 1 Input word", &canopen_input_10byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn11byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI11 1 Input word", &canopen_input_11byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn12byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI12 1 Input word", &canopen_input_12byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn13byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI13 1 Input word", &canopen_input_13byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn14byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI14 1 Input word", &canopen_input_14byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn15byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI15 1 Input word", &canopen_input_15byte, 0, sizeof(uint16_t), PI_READ);
static PI_PARAM_CONFIG(CanopenIn16byte, "Box 1 (R-OP0100A CANopen Master).Inputs.SI16 1 Input word", &canopen_input_16byte, 0, sizeof(uint16_t), PI_READ);


PI_CONFIG_DECLARE(Config, 0,
#if 1
		&DoOut,
		&DiIn,
		&RtdConfig,
		&RtdInputsCh1,
		&AiConfig,
		&AiInput1,
		&AiInput2,
		&AiInput3,
		&AiInput4,
		&HcoConterValue,
		&hcoLatchValue,
		&HcoChan1Status,
		&HcoFrequency,
		&HcoChan2Status,
		&HcoSetConterValue,
		&HcoSetConfig1,
		&HcoSetThreshold0,
		&HcoSetThreshold1,
		&HcoSetfreqDeteTime,
		&HcoSetConfig2,
		
#endif
#if 0
		&CanopenOut1byte,
		&CanopenOut2byte,
		&CanopenOut3byte,
		&CanopenIn1byte,
		&CanopenIn2byte,
		&CanopenIn3byte,
		&CanopenIn4byte,
		&CanopenIn5byte,
		&CanopenIn6byte,
		&CanopenIn7byte,
		&CanopenIn8byte,
		&CanopenIn9byte,
		&CanopenIn10byte,
		&CanopenIn11byte,
		&CanopenIn12byte,
		&CanopenIn13byte,
		&CanopenIn14byte,
		&CanopenIn15byte,
		&CanopenIn16byte,
#endif

		NULL
);


// 优化版 PI_ConfigBuildMapping，兼容固定数组结构体
void PI_ConfigBuildMapping(PI_Configuration* Config, PI_ConfigMapping_t* mapping) 
{
	int readIdx = 0, writeIdx = 0;
    int slave_idx = 0;
    int slave_num = 0;
    uint32_t offset = 0;
    
    if (!Config || !mapping)
    	return;

	slave_num = ect_get_slave_count();

    if (slave_num < 0 || slave_num >= MAX_SLAVES) 
    	return;

    for (int i = 0; Config->ppItems[i] != NULL; i++) 
    {
        PI_ParamsCfg* item = Config->ppItems[i];

        if (!item || !item->VariableName) 
        	continue;
        	
        offset = 0xFFFFFFFF;

		for (slave_idx = 0; slave_idx < slave_num;  slave_idx++)
		{
	        if (item->Type == PI_WRITE) 
	        {
	            for (int j = 0; j < OutputsVarCount[slave_idx]; j++) 
	            {
	                // 按名称匹配，获取偏移
	                if (strcmp(item->VariableName, OutputsVariables[slave_idx][j].Name) == 0) 
	                {
	                    offset = OutputsVariables[slave_idx][j].OffSet;
	                    break;
	                } 
	            }
	            
	            if (offset != 0xFFFFFFFF && writeIdx < 512) 
	            {
	                g_WriteBuffer[writeIdx].item = item;
	                g_WriteBuffer[writeIdx].offset = offset;
	                writeIdx++;
	                break;
	            } 
	        } 
	        else if (item->Type == PI_READ) 
	        {
	            for (int j = 0; j < InputsVarCount[slave_idx]; j++) 
	            {
	                if (strcmp(item->VariableName, InputsVariables[slave_idx][j].Name) == 0) 
	                {
	                    offset = InputsVariables[slave_idx][j].OffSet;
	                    break;
	                }
	            }
	         
	            if (offset != 0xFFFFFFFF && readIdx < 512) 
	            {
	                g_ReadBuffer[readIdx].item = item;
	                g_ReadBuffer[readIdx].offset = offset;
	                readIdx++;
	                break;
	            } 
	        }
	    }

	    if(offset == 0xFFFFFFFF)
	    {
			printf("pi item name no find [%s]\n", item->VariableName);
	    }
    }

    mapping->readItems = g_ReadBuffer;
    mapping->readCount = readIdx;
    mapping->writeItems = g_WriteBuffer;
    mapping->writeCount = writeIdx;
}


void PI_ConfigProcessData(PI_ConfigMapping_t* mapping) 
{
    if (!mapping || !domain1_pd ) return;

   // printf("----- PI_READ variables -----\n");
    for (int i = 0; i < mapping->readCount; i++) 
    {
        PI_ParamsCfg* item = mapping->readItems[i].item;
        uint8_t* addr = domain1_pd + mapping->readItems[i].offset;
        if (!item->pVar) 
        	continue;

        if (item->VarSize <= 1) 
        {
            uint8_t val = EC_READ_U8(addr);
            *(uint8_t*)(item->pVar) = val;
            //printf("[READ] %s Offset=0x%X Value=%u\n", item->VariableName, mapping->readItems[i].offset, val);
        } 
        else if (item->VarSize == 2) 
        {
            uint16_t val = EC_READ_U16(addr);
            *(uint16_t*)(item->pVar) = val;
           // printf("[READ] %s Offset=0x%X Value=%u\n", item->VariableName, mapping->readItems[i].offset, val);
        } 
        else if (item->VarSize == 4) 
        {
            uint32_t val = EC_READ_U32(addr);
            *(uint32_t*)(item->pVar) = val;
           // printf("[READ] %s Offset=0x%X Value=%u\n", item->VariableName, mapping->readItems[i].offset, val);
        } 
        else 
        {
           // printf("[READ] %s Unsupported VarSize %u\n", item->VariableName, item->VarSize);
        }
    }

    //printf("----- PI_WRITE variables -----\n");
    for (int i = 0; i < mapping->writeCount; i++) 
    {
        PI_ParamsCfg* item = mapping->writeItems[i].item;
        uint8_t* addr = domain1_pd + mapping->writeItems[i].offset;
        if (!item->pVar) 
        	continue;

        if (item->VarSize <= 1) 
        {
            uint8_t val = *(uint8_t*)(item->pVar);
            EC_WRITE_U8(addr, val);
           //printf("[WRITE] %s Offset=0x%X Value=0x%02X\n", item->VariableName, mapping->writeItems[i].offset, val);
        } 
        else if (item->VarSize == 2) 
        {
            uint16_t val = *(uint16_t*)(item->pVar);
            EC_WRITE_U16(addr, val);
          //  printf("[WRITE] %s Offset=0x%X Value=0x%04X\n", item->VariableName, mapping->writeItems[i].offset, val);
        } 
        else if (item->VarSize == 4) 
        {
            uint32_t val = *(uint32_t*)(item->pVar);
            EC_WRITE_U32(addr, val);
            //printf("[WRITE] %s Offset=0x%X Value=0x%08X\n", item->VariableName, mapping->writeItems[i].offset, val);
        } 
        else 
        {
           // printf("[WRITE] %s Unsupported VarSize %u\n", item->VariableName, item->VarSize);
        }
    }
}



/* 执行周期1ms */
void user_test1ms(void)
{

	return;
}


/* 执行周期1s */
void user_test1s(void)
{
	static uint16_t do_dir = 0;
	static uint16_t count = 0;
	static uint16_t old_rtd_input = 0;
	float chan1 = 0.0;

	if(count <= 1000)
	{
		count++;
		return;
	}

	count = 0;

	if (0 != hco_conter_value)
	{
		printf("hco_conter_value:%d\n", hco_conter_value);
	}

	if (0 != hco_freq_value)
	{
		printf("hco_freq_value:%u\n", hco_freq_value);
	}

	if (rtd_input != old_rtd_input)
	{
		printf("rtd_input:%d\n", rtd_input);
		old_rtd_input = rtd_input;
	}

	if (!do_dir)
	{
		do_out = 0x0000;
		do_dir = 1;
	}
	else
	{
		do_out = 0xFFFF;
		do_dir = 0;
	}

	if(di_in)
	{
		printf("di_in:0x%x\n", di_in);
	}

	if (ai_input1 > 0)
	{
		printf("ai_input1 %d\n", ai_input1);

		chan1 = 5 * (float)ai_input1 / 32000.0;
		printf("chan1 %.5fV\n", chan1);
	}

	return;
	
}




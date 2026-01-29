
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "parser.h"
#include "tree.h"
#include "ecrt.h"
#include <math.h>
#define MAX_SLAVES 20
#define MAX_MODULE 20
#define MAX_PDOS 20
#define MAX_PDO_ENTRIES 50
#define MAX_INITS 100
#define MAX_VARIABLES 200
#define MAX_STRING_LEN 128
#define MAX_ENTRIES_PER_PDO 200
// typedef struct {
//     uint16_t index;
//     uint8_t subindex;
//     uint8_t bit_length;
// } ec_pdo_entry_info_t;

// typedef struct {
//     uint16_t index;                            // PDO索引
//     ec_pdo_entry_info_t entries[MAX_PDO_ENTRIES];
//     unsigned int n_entries;                    // 当前PDO条目数量
// } ec_pdo_info_t;
int EniParsing(const char *xml_file_path);
typedef struct {
    uint16_t index;
    uint8_t subindex;
    uint16_t data;
} ec_init_cmd_t;

typedef struct {
    unsigned int vendor_id;
    unsigned int product_code;
    char name[MAX_STRING_LEN];  // 添加 name 成员
    ec_pdo_info_t rxpdos[MAX_PDOS];
    ec_pdo_info_t txpdos[MAX_PDOS];
    unsigned int rxpdo_group_count;
    unsigned int txpdo_group_count;

    ec_pdo_entry_info_t rxpdo_entries_linear[MAX_PDOS * MAX_ENTRIES_PER_PDO];
    ec_pdo_entry_info_t txpdo_entries_linear[MAX_PDOS * MAX_ENTRIES_PER_PDO];

    unsigned int rxpdo_entry_counts[MAX_PDOS];
    unsigned int txpdo_entry_counts[MAX_PDOS];
    uint16_t rxpdo_indexes[MAX_PDOS];
    uint16_t txpdo_indexes[MAX_PDOS];

    ec_init_cmd_t initcmds[MAX_INITS];
    unsigned int initcmd_count;

    unsigned int input_bytes;
    unsigned int output_bytes;

    unsigned int module_num;
    uint32_t module_type[MAX_MODULE];
} slave_info_t;

typedef struct {
    char Name[MAX_STRING_LEN];
    char DataType[MAX_STRING_LEN];
    unsigned int Size;   // 字节大小
    unsigned int OffSet; // 偏移字节
} VariableInfo_t;

extern slave_info_t slaves[MAX_SLAVES];

// 供ProcessImage使用，分别为每Slave存储Inputs和Outputs变量及计数
extern VariableInfo_t InputsVariables[MAX_SLAVES][MAX_VARIABLES];
extern int InputsVarCount[MAX_SLAVES];
extern VariableInfo_t OutputsVariables[MAX_SLAVES][MAX_VARIABLES];
extern int OutputsVarCount[MAX_SLAVES];

typedef struct _PI_CONFIG
{
	/*PI ����*/
	const char* VariableName;
	/*���������ĵ�ַ*/
	void*pVar;
	/*����������ƫ����*/
	uint32_t VarOffset;
	/*����PI������size*/
	uint32_t VarSize;
	/*���� PI_Read /PI_WRITE */
	uint8_t Type;
}PI_ParamsCfg;

typedef enum
{
	PI_READ =0x1,
	PI_WRITE =0x2,	
}PI_emum;

typedef struct _PI_Configuration
{
	int hMaster;
	PI_ParamsCfg* ppItems[];
	
}PI_Configuration;


#define PI_PARAM_CONFIG(VarName,VariableName,pVar,Offset,Size,Type) \
		PI_ParamsCfg VarName = {VariableName,pVar,Offset,Size,Type}


#define PI_CONFIG_DECLARE(VarName,hMaster, ...)\
		PI_Configuration VarName = {hMaster,{__VA_ARGS__,NULL}}

typedef struct {
    PI_ParamsCfg* item;
    uint32_t offset;
} PI_ItemOffset_t;

typedef struct {
    int slave_index;       
    PI_ItemOffset_t* readItems;
    int            readCount;
    PI_ItemOffset_t* writeItems;
    int            writeCount;
} PI_ConfigMapping_t;


int ect_get_slave_count(void);

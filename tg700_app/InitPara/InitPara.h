#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iconv.h>
#include <libxml/parser.h>
#include <libxml/tree.h>

#define PARAMETERS_ITEM_SIZE 300

struct init_parameter_t
{
    char cName[128];
    char cType[8]; // 0:float, 1:time
    char cValue[32];
    float fValue;
    char description[128];
};

struct init_parameters_list_t
{
    struct init_parameter_t param[PARAMETERS_ITEM_SIZE];
    int count;
};

void parseInitParaDefXML(const char *filename);
int xml_write_demo(void);

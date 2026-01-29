
#include <libxml/parser.h>
#include <libxml/tree.h>
#include "lib_status_list.h"
#include "lib_misc_info.h"
#define STATUSCODE_ITEM_SIZE 2000

struct status_code_t
{
    char cStatusCode[32];
    char cResetCode[1];
    int iBreakCode;
    int iAlarmCode;
    int iYawCode;
    int iTriggerValue;
    int iResetValue;
    char cRepeatTime[32]; //"T#0ms"
    int iRepeatNumber;
    int iRepeatCode;
    char cActiveDelay[32]; //"T#30s"
    char cResetDelay[32];  //"T#0ms"
    char cEnable[8];       //"TRUE"
    char cClassify[32];    //]="10 Priority=1"
    char cReserved1[32];
    char cReserved2[32];
    char cReserved3[32];
    char cReserved4[32];
    char cReserved5[32];
    char description[128];
};

struct status_codes_list_t
{
    struct status_code_t codes[STATUSCODE_ITEM_SIZE];
    int count;
};



void parseStatusCodeXML(const char *filename);

// 状态列表例程
void statusList_demo_init(void);
void statusList_demo_process(void);
#include "StatusCode.h"
uint32_t iTest_Cnt = 0;
struct status_codes_list_t statusCode_list;
a_status_code_info a_statusCode_msg;
static int parse_statuscode(xmlNodePtr pXmlNode, struct status_code_t *pStatusCode)
{
    xmlChar *pTemp = NULL;

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"StatusCode"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cStatusCode, sizeof(pStatusCode->cStatusCode), "%s", pTemp);
        printf("name:%s\n", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"ResetCode"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cResetCode, sizeof(pStatusCode->cResetCode), "%s", pTemp);
         printf("name:%s\n", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"BreakCode"); // 获取属性
    if (pTemp)
    {
        pStatusCode->iBreakCode = atoi((const char *)pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"AlarmCode"); // 获取属性
    if (pTemp)
    {
        pStatusCode->iAlarmCode = atoi((const char *)pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"YawCode"); // 获取属性
    if (pTemp)
    {
        pStatusCode->iYawCode = atoi((const char *)pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"TriggerValue"); // 获取属性
    if (pTemp)
    {
        pStatusCode->iTriggerValue = atoi((const char *)pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"ResetValue"); // 获取属性
    if (pTemp)
    {
        pStatusCode->iResetValue = atoi((const char *)pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"RepeatNumber"); // 获取属性
    if (pTemp)
    {
        pStatusCode->iRepeatNumber = atoi((const char *)pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"RepeatCode"); // 获取属性
    if (pTemp)
    {
        pStatusCode->iRepeatCode = atoi((const char *)pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"RepeatTime"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cRepeatTime, sizeof(pStatusCode->cRepeatTime), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"ActiveDelay"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cActiveDelay, sizeof(pStatusCode->cActiveDelay), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"ResetDelay"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cResetDelay, sizeof(pStatusCode->cResetDelay), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Enable"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cEnable, sizeof(pStatusCode->cEnable), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Classify"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cClassify, sizeof(pStatusCode->cClassify), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Reserved1"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cReserved1, sizeof(pStatusCode->cReserved1), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Reserved2"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cReserved2, sizeof(pStatusCode->cReserved2), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Reserved3"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cReserved3, sizeof(pStatusCode->cReserved3), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Reserved4"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cReserved4, sizeof(pStatusCode->cReserved4), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Reserved5"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->cReserved5, sizeof(pStatusCode->cReserved5), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Description"); // 获取属性
    if (pTemp)
    {
        snprintf(pStatusCode->description, sizeof(pStatusCode->description), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }
    return 0;
}
// <STATUSCODE StatusCode="sta100001" Description="B200停机超时(安全链紧停超时)" ResetCode="M" BreakCode="50" AlarmCode="0" YawCode="0" TriggerValue="1" ResetValue="0" RepeatTime="T#0ms" RepeatNumber="0" RepeatCode="0" ActiveDelay="T#30s" ResetDelay="T#0ms" Enable="TRUE" Classify="10 Priority=1" Reserved1="0" Reserved2="0" Reserved3="0" Reserved4="0" Reserved5="0"/>
void parseStatusCodeXML(const char *filename)
{
    statusCode_list.count = 0;

    /* 判断传参的xml文件是否存在 */
    if (!file_isexist(filename))
    {
        printf("error: file is not exist!!!\n");
        return;
    }

    xmlKeepBlanksDefault(0); // 设置是否忽略空白节点,比如空格,默认值是0

    /* 1.获取树形结构 */
    xmlDocPtr doc = xmlParseFile(filename);
    if (doc == NULL)
    {
        fprintf(stderr, "Failed to parse %s\n", filename);
        return;
    }
    /* 2.获取根节点 */
    xmlNodePtr root = xmlDocGetRootElement(doc);
    if (root == NULL)
    {
        fprintf(stderr, "Empty document\n");
        xmlFreeDoc(doc);
        return;
    }
    /* 3.确定根节点名是否为"root"，不是则返回 */
    if (xmlStrcmp(root->name, (const xmlChar *)"STATUSCODES"))
    {
        printf("error: root node != STATUSCODES");
        xmlFreeDoc(doc);
        return;
    }

    xmlNodePtr cur = root->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"STATUSCODE")))
        {
            if (statusCode_list.count < STATUSCODE_ITEM_SIZE)
            {
                parse_statuscode(cur, &statusCode_list.codes[statusCode_list.count++]);
                printf("statusCode_list.count:%d\r\n", statusCode_list.count);
            }
        }
        cur = cur->next;
    }

    xmlFreeDoc(doc);
}


void statusList_demo_init(void)
{
    printf("statuslist demo start!\n");
    status_list_init();
    a_statusCode_msg.statusCode = 1;
    a_statusCode_msg.activeTime.year = 2025;
    a_statusCode_msg.activeTime.month = 7;
    a_statusCode_msg.activeTime.day = 30;
    a_statusCode_msg.activeTime.hour = 14;
    a_statusCode_msg.activeTime.minute = 31;
    a_statusCode_msg.activeTime.second = 9.8; // s + ms * 0.001
    a_statusCode_msg.resetTime.year = 2025;
    a_statusCode_msg.resetTime.month = 7;
    a_statusCode_msg.resetTime.day = 30;
    a_statusCode_msg.resetTime.hour = 14;
    a_statusCode_msg.resetTime.minute = 31;
    a_statusCode_msg.resetTime.second = 29.8; // s + ms * 0.001
}

void statusList_demo_process(void)
{
    printf("add a new event:%d\r\n", ++iTest_Cnt);
    add_status_item(a_statusCode_msg);
    a_statusCode_msg.statusCode += 1;
    a_statusCode_msg.activeTime.second += 0.1 * a_statusCode_msg.statusCode; // s + ms * 0.001
    a_statusCode_msg.resetTime.second += 0.1 * a_statusCode_msg.statusCode;  // s + ms * 0.001usleep(20000);
}

#include "InitPara.h"
#include "lib_misc_info.h"

struct init_parameters_list_t init_params_list;

int code_convert(char* from_charset, char* to_charset, char* inbuf, size_t inlen, char* outbuf, size_t outlen)
{
    iconv_t cd;
    char** pin = &inbuf;
    char** pout = &outbuf;
    cd = iconv_open(to_charset,from_charset);
    if(cd == (iconv_t)-1)
    {
        perror("iconv_open");
        return -1;
    }
    memset(outbuf,0,outlen);
    //转换之前打印一下原字符串和每个字符串的二进制值
    printf("%s, len: %d, inbuf: \n", from_charset, strlen(inbuf));
    for(int i = 0; i < inlen; ++i)
    {
        printf("%02x ", inbuf[i]);
    }
    printf("\n\n");
    if(iconv(cd, pin, &inlen, pout, &outlen) == -1)
    {
        perror("iconv");
        iconv_close(cd);
        return -1;
    }
    // strncpy(*pout, *pin, inlen);
    // outlen = inlen;
    iconv_close(cd);
    //打印转换之后的字符串和每个字符串的二进制值(因为outbuf中间会有0，所以不能简单的使用strlen来计算长度)
    printf("%s, len: %ld, outbuf: \n", to_charset, outlen);
    //不能以strlen(outbuf)作为参数2,因为outbuf中间有0，会导致for循环只打印部分的内容
    for(int i = 0; i < outlen; ++i)
    {
        printf("%02x ", outbuf[i]);
    }
    printf("\n\n");
    return 0;
}

char* u2g(char *inbuf) 
{
    int nOutLen = 2 * strlen(inbuf) - 1;
    char* szOut = (char*)malloc(nOutLen);
    if (-1 == code_convert("utf-8","gb2312",inbuf,strlen(inbuf),szOut,nOutLen))
    {
       free(szOut);
       szOut = NULL;
    }
    return szOut;
}  

char* g2u(char *inbuf) 
{    
    //char inbuf[1024] = "CSDN 江南、董少";//转换的字符串
    size_t inbufLen = strlen(inbuf);
    size_t nOutLen = 2 * strlen(inbuf) - 1;
    char* szOut = (char*)malloc(nOutLen);
    if (-1 == code_convert("gb2312","utf-8", inbuf, inbufLen, szOut, nOutLen))
    {
       free(szOut);
       szOut = NULL;
    }
    return szOut;
}
//
static int parse_parameter(xmlNodePtr pXmlNode, struct init_parameter_t *pParam)
{
    xmlChar *pTemp = NULL;

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Name"); // 获取属性
    if (pTemp)
    {
        snprintf(pParam->cName, sizeof(pParam->cName), "%s", pTemp);
        printf("   name:%s\n", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Type"); // 获取属性
    if (pTemp)
    {
        snprintf(pParam->cType, sizeof(pParam->cType), "%s", pTemp);
        xmlFree(pTemp); // 释放
        printf("   Type:%s\n", pParam->cType);
        pTemp = NULL;
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Value"); // 获取属性
    if (pTemp)
    {
        snprintf(pParam->cValue, sizeof(pParam->cValue), "%s", pTemp);
        xmlFree(pTemp); // 释放
        pTemp = NULL;
        if (!xmlStrcmp(pParam->cType, (const xmlChar *)"REAL"))
        {
            pParam->fValue = atof((const char *)pParam->cValue);
            printf("   value:%f\n", pParam->fValue);
        }
    }

    pTemp = xmlGetProp(pXmlNode, (const xmlChar *)"Description"); // 获取属性
    if (pTemp)
    {
        // char* szOut = u2g(pTemp);
        // if(szOut)
        // {
        //     snprintf(pParam->description, sizeof(pParam->description), "%s", szOut);
        //     printf("szOut in:%s\n", szOut);
        //     free(szOut);
        // }
        // else
        // {
        //     snprintf(pParam->description, sizeof(pParam->description), "%s", "描述");
        // }
        snprintf(pParam->description, sizeof(pParam->description), "%s", pTemp);
        xmlFree(pTemp); // 释放
        printf("   Description:%s\n", pParam->description);
        pTemp = NULL;
    }
    return 0;
}
// <Parameter Name="gInitTmpGbxLowMax" Type="REAL" Value="95.0" Description="齿轮箱低速轴温度最大值(℃)"/>
void parseInitParaDefXML(const char *filename)
{
    init_params_list.count = 0;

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
    if (xmlStrcmp(root->name, (const xmlChar *)"InitParameters"))
    {
        printf("error: root node != InitParameters");
        xmlFreeDoc(doc);
        return;
    }

    xmlNodePtr cur = root->xmlChildrenNode;
    while (cur != NULL)
    {
        if ((!xmlStrcmp(cur->name, (const xmlChar *)"Parameter")))
        {
            if (init_params_list.count < PARAMETERS_ITEM_SIZE)
            {
                parse_parameter(cur, &init_params_list.param[init_params_list.count++]);
                printf("init_params_list.parameters_count:%d\r\n", init_params_list.count);
            }
        }
        cur = cur->next;
    }

    xmlFreeDoc(doc);
}
int xml_write_demo(void)
{
    xmlDocPtr doc = xmlNewDoc(BAD_CAST "1.0"); // 定义文档和节点指针
    xmlNodePtr root_node = xmlNewNode(NULL, BAD_CAST "InitParameters");
    xmlDocSetRootElement(doc, root_node); // 设置根节点
    int i;
    char chValue[32];
    for(i = 0; init_params_list.count > i; i++)
    {
        // 建立一个节点，设置其内容和属性，而后加入根结点
        xmlNodePtr node = xmlNewNode(NULL, BAD_CAST "Parameter");
        xmlAddChild(root_node, node);
        memset(chValue, '\0', sizeof(chValue));
        snprintf(chValue, sizeof(chValue), "=%s", init_params_list.param[i].cName);
        xmlNewProp(node, BAD_CAST "Name", BAD_CAST chValue);
        memset(chValue, '\0', sizeof(chValue));
        snprintf(chValue, sizeof(chValue), "=%s", init_params_list.param[i].cType);
        xmlNewProp(node, BAD_CAST "Type", BAD_CAST chValue);
        memset(chValue, '\0', sizeof(chValue));
        snprintf(chValue, sizeof(chValue), "=%s", init_params_list.param[i].cValue);
        xmlNewProp(node, BAD_CAST "Value", BAD_CAST chValue);
        memset(chValue, '\0', sizeof(chValue));
        // char* szOut = g2u(init_params_list.param[i].description);
        // if(szOut)
        // {
        //     
        //     snprintf(chValue, sizeof(chValue), "=%s", szOut);
        //     printf("szOut out:%s\n", szOut);
        //     free(szOut);
        // }
        snprintf(chValue, sizeof(chValue), "=%s", init_params_list.param[i].description);
        xmlNewProp(node, BAD_CAST "Description", BAD_CAST chValue);
    }
    // 存储xml文档
    xmlKeepBlanksDefault(0); // libxml2 global variable .
    xmlIndentTreeOutput = 1; // indent .with \n
    //存储xml文档
    int nRel = xmlSaveFormatFileEnc("CreatedXml_cn.xml", doc, "UTF-8", 1);
    //int nRel = xmlSaveFormatFile("CreateXml.xml", doc, 1);// int nRel = xmlSaveFile("CreateXml.xml", doc);
    if (nRel != -1)
    {
        printf("一个xml文档被建立，写入%d个字节\n", nRel);
    }
    // 释放文档内节点动态申请的内存
    xmlFreeDoc(doc);
    return 1;
}
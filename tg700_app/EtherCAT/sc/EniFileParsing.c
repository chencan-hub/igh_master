#include "EniFileParsing.h"
#include "zlog.h"


slave_info_t slaves[MAX_SLAVES];
static int slave_count = 0;

ec_pdo_entry_info_t pdo_entries_linear[MAX_PDOS * MAX_PDO_ENTRIES];

VariableInfo_t OutputsVariables[MAX_SLAVES][MAX_VARIABLES];
VariableInfo_t InputsVariables[MAX_SLAVES][MAX_VARIABLES];
int OutputsVarCount[MAX_SLAVES] = {0};
int InputsVarCount[MAX_SLAVES] = {0};


int ect_get_slave_count(void)
{
	return slave_count;
}

uint16_t hexstr_to_uint16(const char *str) {
    if (!str) return 0;
    if (str[0] == '#' && (str[1] == 'x' || str[1] == 'X')) {
        return (uint16_t)strtoul(str + 2, NULL, 16);
    } else if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        return (uint16_t)strtoul(str, NULL, 16);
    } else {
        return (uint16_t)strtoul(str, NULL, 10);
    }
}

char* get_child_node_text(xmlNodePtr parent, const char* child_name) {
    for (xmlNodePtr cur = parent->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE &&
            strcmp((const char*)cur->name, child_name) == 0) {
            xmlChar* content = xmlNodeGetContent(cur);
            if (content) {
                char* result = strdup((const char*)content);
                xmlFree(content);
                return result;
            }
        }
    }
    return NULL;
}
// 获取某节点名为child_name的第一个子节点文本，返回新分配字符串，调用者需free
char* get_child_text(xmlNodePtr node, const char* child_name) {
    if (!node || !child_name) return NULL;
    for (xmlNodePtr cur = node->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && strcmp((const char*)cur->name, child_name) == 0) {
            xmlChar* content = xmlNodeGetContent(cur);
            if (!content) return NULL;
            char* text = strdup((const char*)content);
            xmlFree(content);
            return text;
        }
    }
    return NULL;
}
xmlNodePtr find_node_recursive(xmlNodePtr start, const char* name) {
    for (xmlNodePtr cur = start; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE &&
            strcmp((const char*)cur->name, name) == 0) {
            return cur;
        }
        xmlNodePtr found = find_node_recursive(cur->children, name);
        if (found) return found;
    }
    return NULL;
}

int extract_pdo_values_from_sm(xmlNodePtr sm_node, uint16_t* pdo_values, int max_count) {
    if (!sm_node || !pdo_values || max_count <= 0) return 0;
    int count = 0;
    for (xmlNodePtr pdo_node = sm_node->children; pdo_node && count < max_count; pdo_node = pdo_node->next) {
        if (pdo_node->type != XML_ELEMENT_NODE) continue;
        if (strcmp((const char*)pdo_node->name, "Pdo") != 0) continue;
        xmlChar* content = xmlNodeGetContent(pdo_node);
        if (!content) continue;
        uint16_t val = hexstr_to_uint16((const char*)content);
        pdo_values[count++] = val;
        xmlFree(content);
    }
    return count;
}

int parse_pdo_entries(xmlNodePtr processdata_node,
                      const uint16_t* pdo_values, int pdo_count,
                      ec_pdo_entry_info_t* pdo_entries_linear,
                      unsigned int* pdo_entry_counts,
                      uint16_t* pdo_indexes,
                      unsigned int* out_group_count,
                      const char* pdo_tagname,
                      ec_pdo_info_t* pdo_infos) {
    if (!processdata_node || !pdo_values || pdo_count <= 0 || !pdo_entries_linear ||
        !pdo_entry_counts || !pdo_indexes || !out_group_count || !pdo_tagname || !pdo_infos) {
        return -1;
    }

    unsigned int group_count = 0;
    unsigned int linear_index = 0;

    // 遍历每个PDO节点
    for (xmlNodePtr pdo_node = processdata_node->children; pdo_node; pdo_node = pdo_node->next) {
        if (pdo_node->type != XML_ELEMENT_NODE) continue;
        if (strcmp((const char*)pdo_node->name, pdo_tagname) != 0) continue;

        char* index_str = get_child_node_text(pdo_node, "Index");
        if (!index_str) continue;

        uint16_t pdo_index = hexstr_to_uint16(index_str);
        free(index_str);

        // 判断该PDO索引是否包含在给定的pdo_values数组中
        int matched = 0;
        for (int i = 0; i < pdo_count; i++) {
            if (pdo_values[i] == pdo_index) {
                matched = 1;
                break;
            }
        }
        if (!matched) continue;

        if (group_count >= MAX_PDOS) break;

        unsigned int entry_count = 0;
        ec_pdo_entry_info_t* entry_start = &pdo_entries_linear[linear_index];

        // 遍历Entry子节点
        for (xmlNodePtr nodeEntry = pdo_node->children; nodeEntry; nodeEntry = nodeEntry->next) {
            if (nodeEntry->type != XML_ELEMENT_NODE) continue;
            if (strcmp((const char*)nodeEntry->name, "Entry") != 0) continue;

            char* idx_str = get_child_node_text(nodeEntry, "Index");
            char* subidx_str = get_child_node_text(nodeEntry, "SubIndex");
            char* bitlen_str = get_child_node_text(nodeEntry, "BitLen");

            if (!idx_str || !bitlen_str) {
                free(idx_str); free(subidx_str); free(bitlen_str);
                continue;
            }

            uint16_t idx_val = 0;
            uint8_t subidx_val = 0;
            unsigned int bitlen_val = (unsigned int)atoi(bitlen_str);

            // 解析Index，特殊处理"#x0"等情况
            if (strcmp(idx_str, "#x0") == 0) {
                idx_val = 0x0000;
                subidx_val = 0x00;
            } else {
                if (strncmp(idx_str, "#x", 2) == 0 || strncmp(idx_str, "#X", 2) == 0) {
                    idx_val = (uint16_t)strtoul(idx_str + 2, NULL, 16);
                } else {
                    idx_val = (uint16_t)strtoul(idx_str, NULL, 0);
                }
                if (subidx_str) {
                    subidx_val = (uint8_t)strtoul(subidx_str, NULL, 0);
                } else {
                    subidx_val = 0;
                }
            }

            free(idx_str);
            free(subidx_str);
            free(bitlen_str);

            if (bitlen_val == 0 || entry_count >= MAX_ENTRIES_PER_PDO) break;

            // 填充条目
            entry_start[entry_count].index = idx_val;
            entry_start[entry_count].subindex = subidx_val;
            entry_start[entry_count].bit_length = bitlen_val;
            entry_count++;
        }

        if (entry_count == 0) continue;

        pdo_infos[group_count].index = pdo_index;
        pdo_infos[group_count].n_entries = entry_count;
        pdo_infos[group_count].entries = entry_start;
        pdo_entry_counts[group_count] = entry_count;
        pdo_indexes[group_count] = pdo_index;

        linear_index += entry_count;
        group_count++;
    }

    *out_group_count = group_count;
    return 0;
}

// 解析Mailbox->CoE->InitCmds，填充到传入的slave_info_t结构体
int parse_init_cmds(xmlNodePtr coe_node, slave_info_t *slave)
{
    if (!coe_node || !slave)
        return -1;

    xmlNodePtr initcmds_node = find_node_recursive(coe_node->children, "InitCmds");
    if (!initcmds_node)
        return 0; // 没有初始化命令，不是错误

    unsigned int count = 0;
    for (xmlNodePtr cur = initcmds_node->children; cur; cur = cur->next) {
        if (cur->type != XML_ELEMENT_NODE)
            continue;
        if (strcmp((const char*)cur->name, "InitCmd") != 0)
            continue;
        if (count >= MAX_INITS)
            break;

        char *index_str = get_child_text(cur, "Index");
        char *subindex_str = get_child_text(cur, "SubIndex");
        char *data_str = get_child_text(cur, "Data");

        if (!index_str || !data_str) {
            free(index_str); free(subindex_str); free(data_str);
            continue;
        }

        ec_init_cmd_t *cmd = &slave->initcmds[count];
        cmd->index = (uint16_t)strtoul(index_str, NULL, 0);
        cmd->subindex = subindex_str ? (uint8_t)strtoul(subindex_str, NULL, 0) : 0;
        cmd->data = (uint32_t)strtoul(data_str, NULL, 16); // 默认16进制解析

        free(index_str);
        free(subindex_str);
        free(data_str);

        count++;
    }

    slave->initcmd_count = count;
    return 0;
}

// 对单个Slave节点解析Mailbox CoE InitCmds
void parse_initcmds_from_slave_node(xmlNodePtr slave_node, slave_info_t *slave)
{
    if (!slave_node || !slave)
        return;

    xmlNodePtr mailbox_node = NULL;
    for (xmlNodePtr cur = slave_node->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && strcmp((const char*)cur->name, "Mailbox") == 0) {
            mailbox_node = cur;
            break;
        }
    }
    if (!mailbox_node)
        return;

    // 确认 CoE 协议
    int isCoe = 0;
    for (xmlNodePtr cur = mailbox_node->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && strcmp((const char*)cur->name, "Protocol") == 0) {
            xmlChar *content = xmlNodeGetContent(cur);
            if (content && strcmp((const char*)content, "CoE") == 0)
                isCoe = 1;
            if (content)
                xmlFree(content);
            break;
        }
    }
    if (!isCoe)
        return;

    xmlNodePtr coe_node = NULL;
    for (xmlNodePtr cur = mailbox_node->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && strcmp((const char*)cur->name, "CoE") == 0) {
            coe_node = cur;
            break;
        }
    }
    if (!coe_node)
        return;

    parse_init_cmds(coe_node, slave);
}


static int starts_with(const char *str, const char *prefix) {
    if (!str || !prefix) return 0;
    size_t len_pref = strlen(prefix);
    size_t len_str = strlen(str);
    if (len_str < len_pref) return 0;
    return (strncmp(str, prefix, len_pref) == 0);
}

static int contains_substring(const char *str, const char *substr) {
    if (!str || !substr) return 0;
    return (strstr(str, substr) != NULL);
}

static void adjust_datatype(char* datatype, unsigned int size_bytes) {
    if (!datatype) return;
    if (starts_with(datatype, "Status") || starts_with(datatype, "Control")) {
        switch(size_bytes){
            case 1: strcpy(datatype, "USINT"); break;
            case 2: strcpy(datatype, "UINT"); break;
            case 4: strcpy(datatype, "UDINT"); break;
            default: break;
        }
    }
}

// 判断Name是否以某Box前缀开头，例如 "Box 3"
static int name_start_with_box(const char* name, int box_index) {
    if (!name) return 0;
    char prefix[32];
    snprintf(prefix, sizeof(prefix), "Box %d", box_index);
    return (strncmp(name, prefix, strlen(prefix)) == 0);
}



// 计算slave中所有变量的字节长度总和，返回结果
unsigned int calc_slave_output_byte_len(const VariableInfo_t* varsArray, int varCount) {
    if (varCount <= 0) return 0;
    unsigned int maxOffsetAndSize = varsArray[0].OffSet + varsArray[0].Size;
    for (int i = 1; i < varCount; i++) {
        unsigned int endPos = varsArray[i].OffSet + varsArray[i].Size;
        if (endPos > maxOffsetAndSize)
            maxOffsetAndSize = endPos;
    }
    // 注意这里返回的实际字节长度是基于在整个ProcessImage中的偏移计算
    return maxOffsetAndSize - varsArray[0].OffSet;
}

// 输入变量偏移计算函数，基于最后一个slave Outputs结束偏移和SizeLen
// 优化后的变量解析通用函数，支持偏移自动累积，简化并提升可读性和扩展性
int parse_variables_for_box(xmlNodePtr parentNode, VariableInfo_t* varsArray, int box_num,
                            unsigned int baseBitOffs,
                            unsigned int start_offset_bytes) {
    if (!parentNode || !varsArray) return 0;
    int count = 0;

    char box_prefix[32];
    snprintf(box_prefix, sizeof(box_prefix), "Box %d", box_num);

    // 记录第一个变量的BitOffs和字节偏移，后续变量用作增量计算
    unsigned int firstVarBitOffs = 0;
    unsigned int firstVarOffsetBytes = 0;

    for (xmlNodePtr varNode = parentNode->children; varNode; varNode = varNode->next) {
        if (varNode->type != XML_ELEMENT_NODE) continue;
        if (strcmp((const char*)varNode->name, "Variable") != 0) continue;

        char* name = get_child_text(varNode, "Name");
        if (!name) continue;

        if (!starts_with(name, box_prefix)) {
            free(name);
            continue;
        }

        // 排除无意义变量
        if (contains_substring(name, "WcState.") || contains_substring(name, "InfoData")) {
            free(name);
            continue;
        }

        char* datatype = get_child_text(varNode, "DataType");
        char* bitsize_str = get_child_text(varNode, "BitSize");
        char* bitoffs_str = get_child_text(varNode, "BitOffs");

        if (!datatype || !bitsize_str || !bitoffs_str) {
            free(name); free(datatype); free(bitsize_str); free(bitoffs_str);
            continue;
        }

        unsigned int bitSize = (unsigned int)atoi(bitsize_str);
        unsigned int bitOffs = (unsigned int)atoi(bitoffs_str);
        free(bitsize_str);
        free(bitoffs_str);

        if (bitSize == 0) {
            free(name); free(datatype);
            continue;
        }

        unsigned int size_bytes = (bitSize + 7) / 8;

        adjust_datatype(datatype, size_bytes);

        unsigned int offset_bytes = 0;

        if (count == 0) {
            // 首个变量的BitOffs作为基准，偏移以start_offset_bytes为基准叠加偏移
            firstVarBitOffs = bitOffs;
            offset_bytes = start_offset_bytes; // 直接用传入的累积起始偏移作为首变量偏移基准
            firstVarOffsetBytes = offset_bytes;
        } else {
            // 之后的变量偏移 = 首变量偏移 + (当前BitOffs - 首变量BitOffs)/8
            unsigned int bit_diff = (bitOffs >= firstVarBitOffs) ? (bitOffs - firstVarBitOffs) : 0;
            offset_bytes = firstVarOffsetBytes + (bit_diff / 8);
        }

        strncpy(varsArray[count].Name, name, MAX_STRING_LEN - 1);
        varsArray[count].Name[MAX_STRING_LEN - 1] = '\0';
        strncpy(varsArray[count].DataType, datatype, MAX_STRING_LEN - 1);
        varsArray[count].DataType[MAX_STRING_LEN - 1] = '\0';
        varsArray[count].Size = size_bytes;
        varsArray[count].OffSet = offset_bytes;

        free(name);
        free(datatype);

        count++;
        if (count >= MAX_VARIABLES) break;
    }

    return count;
}
unsigned int calculate_size_len(const slave_info_t* lastSlave) {
    if (!lastSlave || lastSlave->rxpdo_group_count == 0) {
        dzlog_error("[SizeLen] lastSlave is NULL or no rxpdo groups\n");
        return 0;
    }

    // 取最后一个RxPDO组
    unsigned int lastGroupIdx = lastSlave->rxpdo_group_count - 1;
    const ec_pdo_info_t* lastGroup = &lastSlave->rxpdos[lastGroupIdx];

    if (lastGroup->n_entries == 0 || lastGroup->entries == NULL) {
        dzlog_error("[SizeLen] last RxPDO group has no entries or entries pointer is NULL\n");
        return 0;
    }

    // 取该组最后一个条目
    const ec_pdo_entry_info_t* lastEntry = &lastGroup->entries[lastGroup->n_entries - 1];

    dzlog_info("[SizeLen] Last entry in last RxPDO group: index=0x%04X, subindex=0x%02X, bit_length=%u\n",
           lastEntry->index, lastEntry->subindex, lastEntry->bit_length);

    unsigned int bit_len_bytes = 0;
    if (lastEntry->bit_length > 0) {
        bit_len_bytes = (lastEntry->bit_length + 7) / 8;
        if (bit_len_bytes < 1) bit_len_bytes = 1;
    }

    int index_zero = (lastEntry->index == 0);
    int subindex_zero = (lastEntry->subindex == 0);

    int lastSlaveIdx = slave_count - 1;
    if (lastSlaveIdx < 0) {
        dzlog_error("[SizeLen] invalid lastSlaveIdx\n");
        return 0;
    }
    int lastOutputVarCount = OutputsVarCount[lastSlaveIdx];
    if (lastOutputVarCount <= 0) {
        dzlog_error("[SizeLen] No output variables for last slave\n");
        return 0;
    }
    const VariableInfo_t* lastOutputVar = &OutputsVariables[lastSlaveIdx][lastOutputVarCount - 1];
    if (!lastOutputVar) {
        dzlog_error("[SizeLen] lastOutputVar is NULL\n");
        return 0;
    }

    dzlog_info("[SizeLen] Last output var: Name='%s', DataType='%s', Size=%u, Offset=%u\n",
           lastOutputVar->Name, lastOutputVar->DataType, lastOutputVar->Size, lastOutputVar->OffSet);

    int is_bit_type = (strcmp(lastOutputVar->DataType, "BIT") == 0);

    if (index_zero && subindex_zero) {
        if (is_bit_type) {
            dzlog_info("[SizeLen] Return bit_len_bytes=%u\n", bit_len_bytes);
            return bit_len_bytes;
        } else {
            unsigned int result = lastOutputVar->Size + bit_len_bytes;
            dzlog_info("[SizeLen] Return lastOutputVar->Size + bit_len_bytes = %u + %u = %u\n",
                   lastOutputVar->Size, bit_len_bytes, result);
            return result;
        }
    } else {
        dzlog_info("[SizeLen] Return lastOutputVar->Size=%u\n", lastOutputVar->Size);
        return lastOutputVar->Size;
    }
}

// 获取最后一个slave Outputs最后一个Variable的Offset
unsigned int get_last_output_var_offset() {
    if (slave_count <= 0) return 0;
    const int lastSlaveIdx = slave_count - 1;
    int varCount = OutputsVarCount[lastSlaveIdx];
    if (varCount <= 0) return 0;
    return OutputsVariables[lastSlaveIdx][varCount - 1].OffSet;
}

// 计算 Inputs 区第一个变量起始偏移
unsigned int get_inputs_start_offset() {
    // 结合需求，Inputs第一个变量的OffSet = 最后一个slave最后一个output变量的OffSet + SizeLen
    if (slave_count <= 0) return 0;

    int lastSlaveIdx = slave_count - 1;
    unsigned int lastOutVarOffset = get_last_output_var_offset();
    unsigned int sizeLen = calculate_size_len(&slaves[lastSlaveIdx]);

    return lastOutVarOffset + sizeLen;
}
// 计算变量数组末端偏移：最大(Offset + Size)
unsigned int get_vars_end_offset(const VariableInfo_t* varsArray, int varCount) {
    if (varCount <= 0 || !varsArray) return 0;
    unsigned int maxEnd = 0;
    for (int i = 0; i < varCount; i++) {
        unsigned int end = varsArray[i].OffSet + varsArray[i].Size;
        if (end > maxEnd) maxEnd = end;
    }
    return maxEnd;
}
// 解析 Inputs 时传入准确的起始偏移
int parse_process_image(xmlNodePtr configNode) {
    if (!configNode) return -1;

    xmlNodePtr processImageNode = find_node_recursive(configNode->children, "ProcessImage");
    if (!processImageNode) {
        dzlog_error("No ProcessImage node found\n");
        return -1;
    }

    xmlNodePtr inputsNode = find_node_recursive(processImageNode->children, "Inputs");
    xmlNodePtr outputsNode = find_node_recursive(processImageNode->children, "Outputs");
    if (!inputsNode || !outputsNode) {
        dzlog_error("Inputs or Outputs node missing in ProcessImage\n");
        return -1;
    }

    const unsigned int baseBitOffs = 312;    // 你的基准偏移

    unsigned int output_cumulative_offset = 0;

    // 先解析所有slave的Outputs变量，递增偏移
    for (int i = 0; i < slave_count; i++) {
        OutputsVarCount[i] = parse_variables_for_box(outputsNode, OutputsVariables[i], i + 1,
                                                    baseBitOffs, output_cumulative_offset);
        output_cumulative_offset = get_vars_end_offset(OutputsVariables[i], OutputsVarCount[i]);
    }

    // 计算Inputs起始偏移：最后一个slave最后一个Output变量Offset + SizeLen
    unsigned int input_start_offset = get_inputs_start_offset();

    unsigned int input_cumulative_offset = input_start_offset;

    // 解析所有slave的Inputs变量，偏移连续
    for (int i = 0; i < slave_count; i++) {
        InputsVarCount[i] = parse_variables_for_box(inputsNode, InputsVariables[i], i + 1,
                                                   baseBitOffs, input_cumulative_offset);
        input_cumulative_offset = get_vars_end_offset(InputsVariables[i], InputsVarCount[i]);
    }

    return 0;
}
// 新增函数：解析ProcessData下Send和Recv节点，获取BitLength，计算输入输出字节数
static int parse_processdata_send_recv(xmlNodePtr processdata_node, slave_info_t *si) {
    if (!processdata_node || !si) return -1;

    xmlNodePtr send_node = find_node_recursive(processdata_node->children, "Send");
    xmlNodePtr recv_node = find_node_recursive(processdata_node->children, "Recv");

    // 解析Send中的BitLength，转成字节数
    if (send_node) {
        char* bitlen_str = get_child_text(send_node, "BitLength");
        if (bitlen_str) {
            unsigned int bitlen = (unsigned int)atoi(bitlen_str);
            free(bitlen_str);
            si->output_bytes = (bitlen + 7) / 8;  // 向上取整字节数
        } else {
            dzlog_error("Slave[%s] Send BitLength missing\n", si->name);
            si->output_bytes = 0;
        }
    } else {
        dzlog_error("Slave[%s] missing Send node\n", si->name);
        si->output_bytes = 0;
    }

    // 解析Recv中的BitLength，转成字节数
    if (recv_node) {
        char* bitlen_str = get_child_text(recv_node, "BitLength");
        if (bitlen_str) {
            unsigned int bitlen = (unsigned int)atoi(bitlen_str);
            free(bitlen_str);
            si->input_bytes = (bitlen + 7) / 8;  // 向上取整字节数
        } else {
            dzlog_error("Slave[%s] Recv BitLength missing\n", si->name);
            si->input_bytes = 0;
        }
    } else {
        dzlog_error("Slave[%s] missing Recv node\n", si->name);
        si->input_bytes = 0;
    }

    return 0;
}
int parse_slave(xmlNodePtr slave_node, int slave_index){
    if (!slave_node || slave_index < 0 || slave_index >= MAX_SLAVES) return -1;
    slave_info_t *si = &slaves[slave_index];
    memset(si, 0, sizeof(slave_info_t));

    // 先找到<Info>节点
    xmlNodePtr info_node = NULL;
    for (xmlNodePtr cur = slave_node->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && strcmp((const char*)cur->name, "Info") == 0) {
            info_node = cur;
            break;
        }
    }
    if (!info_node) {
        dzlog_error("Slave[%d] missing Info node\n", slave_index);
        return -1;
    }

    char *vendor_str = get_child_text(info_node, "VendorId");
    char *product_str = get_child_text(info_node, "ProductCode");
    char *name_str = get_child_text(info_node, "Name");

    if (vendor_str) {
        si->vendor_id = (unsigned int)strtoul(vendor_str, NULL, 0); // 自动判断进制
        free(vendor_str);
    } else {
        si->vendor_id = 0;
        dzlog_error("Slave[%d] VendorId missing\n", slave_index);
    }

    if (product_str) {
        si->product_code = (unsigned int)strtoul(product_str, NULL, 0);
        free(product_str);
    } else {
        si->product_code = 0;
        dzlog_error("Slave[%d] ProductCode missing\n", slave_index);
    }

    if (name_str) {
        strncpy(si->name, name_str, MAX_STRING_LEN-1);
        si->name[MAX_STRING_LEN-1] = '\0';
        free(name_str);
    } else {
        si->name[0] = '\0';
        dzlog_error("Slave[%d] Name missing\n", slave_index);
    }

    dzlog_info("Parsed Slave[%d]: VendorId=0x%x, ProductCode=0x%x, Name='%s'\n",
           slave_index, si->vendor_id, si->product_code, si->name);


    xmlNodePtr processdata_node = find_node_recursive(slave_node->children, "ProcessData");
    if (!processdata_node) {
        dzlog_error("Slave %d missing ProcessData node\n", slave_index);
        return -1;
    }
 // 新增：解析Send和Recv BitLength，计算字节数
    if (parse_processdata_send_recv(processdata_node, si) < 0) {
        dzlog_error("Slave %d parse Send/Recv BitLength failed\n", slave_index);
    } else {
        dzlog_info("Slave[%d] Input bytes = %u, Output bytes = %u\n",
               slave_index, si->input_bytes, si->output_bytes);
    }
    xmlNodePtr sm2_node = find_node_recursive(processdata_node->children, "Sm2");
    xmlNodePtr sm3_node = find_node_recursive(processdata_node->children, "Sm3");
    if (!sm2_node || !sm3_node) {
        dzlog_error("Slave %d missing Sm2 or Sm3 node\n", slave_index);
        return -1;
    }

    uint16_t sm2_pdos[MAX_PDOS] = {0};
    int sm2_pdo_count = extract_pdo_values_from_sm(sm2_node, sm2_pdos, MAX_PDOS);
    uint16_t sm3_pdos[MAX_PDOS] = {0};
    int sm3_pdo_count = extract_pdo_values_from_sm(sm3_node, sm3_pdos, MAX_PDOS);

    memset(si->rxpdo_entry_counts, 0, sizeof(si->rxpdo_entry_counts));
    memset(si->txpdo_entry_counts, 0, sizeof(si->txpdo_entry_counts));
    memset(si->rxpdo_indexes, 0, sizeof(si->rxpdo_indexes));
    memset(si->txpdo_indexes, 0, sizeof(si->txpdo_indexes));
    si->rxpdo_group_count = 0;
    si->txpdo_group_count = 0;

    if (parse_pdo_entries(processdata_node, sm2_pdos, sm2_pdo_count,
                          si->rxpdo_entries_linear, si->rxpdo_entry_counts,
                          si->rxpdo_indexes, &si->rxpdo_group_count,
                          "RxPdo", si->rxpdos) < 0) {
        dzlog_error("Slave %d parse RxPDO failed\n", slave_index);
    }

    if (parse_pdo_entries(processdata_node, sm3_pdos, sm3_pdo_count,
                          si->txpdo_entries_linear, si->txpdo_entry_counts,
                          si->txpdo_indexes, &si->txpdo_group_count,
                          "TxPdo", si->txpdos) < 0) {
        dzlog_error("Slave %d parse TxPDO failed\n", slave_index);
    }

    // if (parse_initcmds_from_mailbox(slave_node, si) < 0) {
    //     fprintf(stderr, "Slave %d parse InitCmds failed\n", slave_index);
    // }

    return 0;
}

// 打印解析结果
void print_parsed_info() 
{
    dzlog_info("Parsed %d slaves\n", slave_count);

    for (int i = 0; i < slave_count; i++) {
        slave_info_t *si = &slaves[i];

        dzlog_info("\nSlave[%d]: VendorId=0x%X, ProductCode=0x%X\n", i, si->vendor_id, si->product_code);

        dzlog_info("  RxPDO Groups (%u):\n", si->rxpdo_group_count);
        for (unsigned int g = 0; g < si->rxpdo_group_count; g++) {
            const ec_pdo_info_t *pdog = &si->rxpdos[g];
            dzlog_info("    RxPDO 0x%04X, entries: %u\n", pdog->index, pdog->n_entries);
            for (unsigned int e = 0; e < pdog->n_entries && e < MAX_ENTRIES_PER_PDO; e++) {
                const ec_pdo_entry_info_t *entry = &pdog->entries[e];
                dzlog_info("      Entry %u: Index=0x%04X, SubIndex=0x%02X, BitLength=%u\n",
                       e, entry->index, entry->subindex, entry->bit_length);
            }
        }

        dzlog_info("  TxPDO Groups (%u):\n", si->txpdo_group_count);
        for (unsigned int g = 0; g < si->txpdo_group_count; g++) {
            const ec_pdo_info_t *pdog = &si->txpdos[g];
            dzlog_info("    TxPDO 0x%04X, entries: %u\n", pdog->index, pdog->n_entries);
            for (unsigned int e = 0; e < pdog->n_entries && e < MAX_ENTRIES_PER_PDO; e++) {
                const ec_pdo_entry_info_t *entry = &pdog->entries[e];
                dzlog_info("      Entry %u: Index=0x%04X, SubIndex=0x%02X, BitLength=%u\n",
                       e, entry->index, entry->subindex, entry->bit_length);
            }
        }

        dzlog_info("  InitCmds (%u):\n", si->initcmd_count);
        for (unsigned int c = 0; c < si->initcmd_count; c++) {
            ec_init_cmd_t *initcmd = &si->initcmds[c];
            dzlog_info("    InitCmd[%u]: Index=0x%X, SubIndex=0x%X, Data=0x%X\n",
                   c, initcmd->index, initcmd->subindex, initcmd->data);
        }
#if 0
        printf("  Outputs Variables (%d):\n", OutputsVarCount[i]);
        for (int v = 0; v < OutputsVarCount[i]; v++) {
            printf("    Name='%s' DataType='%s' Size=%u Offset=%u\n",
                   OutputsVariables[i][v].Name,
                   OutputsVariables[i][v].DataType,
                   OutputsVariables[i][v].Size,
                   OutputsVariables[i][v].OffSet);
        }

        printf("  Inputs Variables (%d):\n", InputsVarCount[i]);
        for (int v = 0; v < InputsVarCount[i]; v++) {
            printf("    Name='%s' DataType='%s' Size=%u Offset=%u\n",
                   InputsVariables[i][v].Name,
                   InputsVariables[i][v].DataType,
                   InputsVariables[i][v].Size,
                   InputsVariables[i][v].OffSet);
        }
#endif
    }
}

// 多从站解析主入口
// 解析所有Slave节点
int parse_all_slaves(xmlNodePtr configNode) {
    if (!configNode) return -1;

    xmlNodePtr slave_node = NULL;
    slave_count = 0;
    for (slave_node = configNode->children; slave_node; slave_node = slave_node->next) {
        if (slave_node->type != XML_ELEMENT_NODE) continue;
        if (strcmp((const char*)slave_node->name, "Slave") == 0) {
            if (slave_count >= MAX_SLAVES) {
                dzlog_error("Slave count exceed max %d\n", MAX_SLAVES);
                break;
            }
            if (parse_slave(slave_node, slave_count) == 0)
                slave_count++;
        }
    }

    if (slave_count == 0) {
        dzlog_error("No slaves parsed\n");
        return -1;
    }

    return 0;
}

// ENI解析总入口
int EniParsing(const char *xml_file_path) {
    if (!xml_file_path) {
        dzlog_error("XML file path is NULL\n");
        return -1;
    }

    xmlInitParser();
    xmlDocPtr doc = xmlReadFile(xml_file_path, NULL, 0);
    if (!doc) {
        dzlog_error("Failed to open XML file: %s\n", xml_file_path);
        xmlCleanupParser();
        return -1;
    }

    xmlNodePtr root = xmlDocGetRootElement(doc);
    if (!root || strcmp((const char*)root->name, "EtherCATConfig") != 0) {
        dzlog_error("Invalid ENI XML root\n");
        xmlFreeDoc(doc);
        xmlCleanupParser();
        return -1;
    }

    xmlNodePtr configNode = find_node_recursive(root->children, "Config");
    if (!configNode) {
        dzlog_error("No Config node found under EtherCATConfig\n");
        xmlFreeDoc(doc);
        xmlCleanupParser();
        return 1;
    }
    if (parse_all_slaves(configNode) != 0) {
        dzlog_error("Failed to parse slaves\n");
        xmlFreeDoc(doc);
        xmlCleanupParser();
        return 1;
    }
    if (parse_process_image(configNode) != 0) {
        dzlog_error("Failed to parse ProcessImage\n");
        xmlFreeDoc(doc);
        xmlCleanupParser();
        return 1;
    }
      // 解析每个Slave的InitCmds
    int slave_index = 0;
    for (xmlNodePtr cur = configNode->children; cur; cur = cur->next) {
        if (cur->type == XML_ELEMENT_NODE && strcmp((const char*)cur->name, "Slave") == 0) {
            if (slave_index >= slave_count)
                break;
            parse_initcmds_from_slave_node(cur, &slaves[slave_index]);
            slave_index++;
        }
    }
    // 打印测试
   	print_parsed_info();

    xmlFreeDoc(doc);
    xmlCleanupParser();

    return 0;
}

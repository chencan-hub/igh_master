#ifdef __cplusplus
extern "C" {
#endif

/*
 *    Authour:WuLiang
 *    Email:jxustwl@163.com 
 */

#include "ec_common_configs_define.h"

/* Master 0, Slave 1, "EL1859"
 * Vendor ID:       0x00000002
 * Product code:    0x07433052
 * Revision number: 0x00120000
 */

ec_pdo_entry_info_t slave_1_pdo_entries[] = {
    {0x7080, 0x01, 1}, /* Output */
    {0x7090, 0x01, 1}, /* Output */
    {0x70a0, 0x01, 1}, /* Output */
    {0x70b0, 0x01, 1}, /* Output */
    {0x70c0, 0x01, 1}, /* Output */
    {0x70d0, 0x01, 1}, /* Output */
    {0x70e0, 0x01, 1}, /* Output */
    {0x70f0, 0x01, 1}, /* Output */
    {0x6000, 0x01, 1}, /* Input */
    {0x6010, 0x01, 1}, /* Input */
    {0x6020, 0x01, 1}, /* Input */
    {0x6030, 0x01, 1}, /* Input */
    {0x6040, 0x01, 1}, /* Input */
    {0x6050, 0x01, 1}, /* Input */
    {0x6060, 0x01, 1}, /* Input */
    {0x6070, 0x01, 1}, /* Input */
};

ec_pdo_info_t slave_1_pdos[] = {
    {0x1608, 1, slave_1_pdo_entries + 0}, /* Channel 9 */
    {0x1609, 1, slave_1_pdo_entries + 1}, /* Channel 10 */
    {0x160a, 1, slave_1_pdo_entries + 2}, /* Channel 11 */
    {0x160b, 1, slave_1_pdo_entries + 3}, /* Channel 12 */
    {0x160c, 1, slave_1_pdo_entries + 4}, /* Channel 13 */
    {0x160d, 1, slave_1_pdo_entries + 5}, /* Channel 14 */
    {0x160e, 1, slave_1_pdo_entries + 6}, /* Channel 15 */
    {0x160f, 1, slave_1_pdo_entries + 7}, /* Channel 16 */
    {0x1a00, 1, slave_1_pdo_entries + 8}, /* Channel 1 */
    {0x1a01, 1, slave_1_pdo_entries + 9}, /* Channel 2 */
    {0x1a02, 1, slave_1_pdo_entries + 10}, /* Channel 3 */
    {0x1a03, 1, slave_1_pdo_entries + 11}, /* Channel 4 */
    {0x1a04, 1, slave_1_pdo_entries + 12}, /* Channel 5 */
    {0x1a05, 1, slave_1_pdo_entries + 13}, /* Channel 6 */
    {0x1a06, 1, slave_1_pdo_entries + 14}, /* Channel 7 */
    {0x1a07, 1, slave_1_pdo_entries + 15}, /* Channel 8 */
};

ec_sync_info_t slave_1_syncs[] = {
    {0, EC_DIR_OUTPUT, 8, slave_1_pdos + 0, EC_WD_ENABLE},
    {1, EC_DIR_INPUT, 8, slave_1_pdos + 8, EC_WD_DISABLE},
    {0xff}
};

/* Master 0, Slave 2, "EL4024"
 * Vendor ID:       0x00000002
 * Product code:    0x0fb83052
 * Revision number: 0x00150000
 */

ec_pdo_entry_info_t slave_2_pdo_entries[] = {
    {0x7000, 0x01, 16}, /* Analog output */
    {0x7010, 0x01, 16}, /* Analog output */
    {0x7020, 0x01, 16}, /* Analog output */
    {0x7030, 0x01, 16}, /* Analog output */
};

ec_pdo_info_t slave_2_pdos[] = {
    {0x1600, 1, slave_2_pdo_entries + 0}, /* AO RxPDO-Map Outputs Ch.1 */
    {0x1601, 1, slave_2_pdo_entries + 1}, /* AO RxPDO-Map Outputs Ch.2 */
    {0x1602, 1, slave_2_pdo_entries + 2}, /* AO RxPDO-Map Outputs Ch.3 */
    {0x1603, 1, slave_2_pdo_entries + 3}, /* AO RxPDO-Map Outputs Ch.4 */
};

ec_sync_info_t slave_2_syncs[] = {
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 4, slave_2_pdos + 0, EC_WD_DISABLE},
    {3, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {0xff}
};

//Last element in slaves_id_info is '{-1,-1,-1, -1}'to indicate end of array
//slaves_id_info[i] slave_i Id info
//Size SLAVE_COUNT+1
SlaveIdInfo_T slaves_id_info[4] = {
	{0, 0, 0x00000002, 0x07433052},
	{0, 1, 0x00000002, 0x0fb83052},
	{0, 2, , },
	{-1, -1, -1, -1}
};

//Last element in slaves_specified_info is slave_id_info is '{-1,-1,-1, -1}'
//slaves_specified_info[i] slave_i info
//Size SLAVE_COUNT+1
SlaveSpecifiedInfo_T slaves_specified_info[4] = {
	{{0, 0, 0x00000002, 0x07433052}, slave_0_pdo_entries, 25, slave_0_pdos, 44, slave_0_syncs, 50},
	{{0, 1, 0x00000002, 0x0fb83052}, slave_1_pdo_entries, 54, slave_1_pdos, 42, slave_1_syncs, 31},
	{{0, 2, , }, slave_2_pdo_entries, , slave_2_pdos, , slave_2_syncs, },
	{{-1, -1, -1, -1}}
};

#ifdef __cplusplus
}
#endif


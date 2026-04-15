#define _GNU_SOURCE 
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h> /* clock_gettime() */
#include <sys/mman.h> /* mlockall() */
#include <sched.h> /* sched_setscheduler() */

/****************************************************************************/

#include "EniFileParsing.h"
#include <pthread.h>
// #include <stdatomic.h>
/****************************************************************************/
int ECAT_Run(const char *xml_file_path);
/** Task period in ns. */
//#define PERIOD_NS   (2000000)

#define MAX_SAFE_STACK (8 * 1024) /* The maximum stack size which is
                                     guranteed safe to access without
                                     faulting */
#define FREQUENCY 1000
#define CLOCK_TO_USE CLOCK_MONOTONIC
#define MEASURE_TIMING  1
/****************************************************************************/

#define sign(val) \
    ({ typeof (val) _val = (val); \
    ((_val > 0) - (_val < 0)); })


/* Constants */
#define NSEC_PER_SEC (1000000000)
#define PERIOD_NS (1000000)
#define DIFF_NS(A, B) (((B).tv_sec - (A).tv_sec) * NSEC_PER_SEC + \
        (B).tv_nsec - (A).tv_nsec)

#define TIMESPEC2NS(T) ((uint64_t) (T).tv_sec * NSEC_PER_SEC + (T).tv_nsec)
static unsigned int sync_ref_counter = 10;

// process data
static uint8_t *domain1_pd = NULL;
static size_t domain1_data_size = 0;

static uint8_t *domain2_pd = NULL;
static size_t domain2_data_size = 0;

// ==== 映射缓存buffer（简化起见用static） ====
static PI_ItemOffset_t g_ReadBuffer[512];
static PI_ItemOffset_t g_WriteBuffer[512];

 PI_ConfigMapping_t mapping;

 typedef struct {
    unsigned long count;
    long total_ns;
    long max_ns;
    long min_ns;
    time_t last_sec;
} Stats;

/****************************************************************************/
// SDO通信结构体
typedef struct {
    uint16_t slave_pos;
    uint16_t index;
    uint8_t subindex;
    uint64_t write_data;
    uint64_t read_data;
    int write_result;
    int read_result;
    pthread_mutex_t lock;
} SDOTransaction;

// 全局变量
static SDOTransaction sdo_trans = {
    .slave_pos = 1,
    .index = 0x3400,
    .subindex = 0x01,
    .write_data = 0x0618030200000000,
    .read_data = 0,
    .write_result = -1,
    .read_result = -1,
    .lock = PTHREAD_MUTEX_INITIALIZER
};
static pthread_t sdo_thread;
static int sdo_running = 1;

void ecat_status_check(void);
void hex_debug(uint8_t*date, uint16_t date_len);
void hex_debug_process_data(void);
int tgic_ecat_master_write_slave_sdo(uint16_t slave_pos, 
											uint16_t index,
											uint8_t subindex, 
											const uint8_t *data,
											size_t data_size);
											
int tgic_ecat_master_read_slave_sdo(uint16_t slave_pos, 
											uint16_t index,
											uint8_t subindex, 
											uint8_t *data,
											size_t data_size);



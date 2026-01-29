
#ifndef __LIB_THREAD_H_
#define __LIB_THREAD_H_

#define SEM_WAIT_TIMEOUT (-1)

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

typedef struct thread_s *thread_t;

typedef void *semaphore_t;
typedef void *(*thread_entry)(void *);

extern thread_t thread_create(thread_entry entry, void *param, uint32_t is_once);
extern void thread_start(thread_t thread);
extern void thread_stop(thread_t thread);
extern void thread_sleep(uint32_t ms);

extern semaphore_t semaphore_create(int32_t init_val);
extern int32_t semaphore_timewait(semaphore_t sem, uint32_t ms);
extern void semaphore_wait(semaphore_t sem);
extern void semaphore_post(semaphore_t sem);
extern void semaphore_destroy(semaphore_t sem);

#ifdef __cplusplus
}
#endif

#endif  /*  __LIB_THREAD_H_  */

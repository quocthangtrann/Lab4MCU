/*
 * schd.h
 *
 *  Created on: Oct 23, 2025
 *      Author: Tran
 */

#ifndef INC_SCHED_H_
#define INC_SCHED_H_

#define NO_TASK_ID 0

#include "main.h"
#include <stdlib.h>

typedef enum {
    ERROR_SCH_NO_ERROR = 0,
    ERROR_SCH_TOO_MANY_TASKS = 1,
    ERROR_SCH_CANNOT_DELETE_TASK = 2,
    ERROR_SCH_WAITING_FOR_SLAVE_TO_ACK = 3,
    ERROR_SCH_WAITING_FOR_START_COMMAND_FROM_MASTER = 4,
    ERROR_SCH_ONE_OR_MORE_SLAVES_DID_NOT_START = 5,
    ERROR_SCH_LOST_SLAVE = 6,
    ERROR_SCH_CAN_BUS_ERROR = 7,
    ERROR_I2C_WRITE_BYTE_AT24C64 = 8
} SCH_Error_Code_t;

typedef struct sTask {
    void (*pTask)(void);
    uint32_t Delay;
    uint32_t Period;
    uint8_t RunMe;
    uint32_t TaskID;
    struct sTask *next;
} sTask;

extern sTask *head;
extern SCH_Error_Code_t Error_code_G;

void SCH_Init(void);
void SCH_Update(void);
uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD);
void SCH_Dispatch_Tasks(void);
uint8_t SCH_Delete_Task(uint32_t taskID);

#endif /* INC_SCHED_H_ */

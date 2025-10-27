/*
 * sched.c
 *
 *  Created on: Oct 23, 2025
 *      Author: Tran
 */



#include "main.h"
#include "sched.h"

sTask *head = NULL;
SCH_Error_Code_t Error_code_G = ERROR_SCH_NO_ERROR;

static void SCH_Delete_Task_Internal(sTask *task) {
    task->pTask = NULL;
    task->Delay = 0;
    task->Period = 0;
    task->RunMe = 0;
    task->TaskID = NO_TASK_ID;
}

void SCH_Init(void) {
    while (head != NULL) {
        sTask *temp = head;
        head = head->next;
        free(temp);
    }
    Error_code_G = ERROR_SCH_NO_ERROR;
}

void SCH_Update(void) {
    sTask *temp = head;
    while (temp != NULL) {
        if (temp->Delay == 0) {
            temp->RunMe = 1;
            if (temp->Period) {
                temp->Delay = temp->Period;
            }
        } else {
            temp->Delay -= 1;
        }
        temp = temp->next;
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) {
    sTask *new_task = (sTask *)malloc(sizeof(sTask));
    if (new_task == NULL) {
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return 0;
    }

    new_task->pTask = pFunction;
    new_task->Delay = DELAY;
    new_task->Period = PERIOD;
    new_task->RunMe = 0;
    static uint32_t id = 0;
    new_task->TaskID = ++id;
    new_task->next = NULL;

    if (head == NULL) {
        head = new_task;
    } else {
        sTask *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_task;
    }
    return new_task->TaskID;
}

void SCH_Dispatch_Tasks(void) {
    sTask *temp = head;
    sTask *prev = NULL;
    while (temp != NULL) {
        if (temp->RunMe > 0) {
            (*temp->pTask)();
            temp->RunMe = 0;
            if (temp->Period == 0) {
                sTask *to_delete = temp;
                if (prev == NULL) {
                    head = temp->next;
                } else {
                    prev->next = temp->next;
                }
                temp = temp->next;
                free(to_delete);
                continue;
            }
        }
        prev = temp;
        temp = temp->next;
    }
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    sTask *temp = head;
    sTask *prev = NULL;
    while (temp != NULL && temp->TaskID != taskID) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        return 1;
    }
    if (prev == NULL) {
        head = temp->next;
    } else {
        prev->next = temp->next;
    }
    free(temp);
    return 0;
}


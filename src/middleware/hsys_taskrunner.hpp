
#include <stdio.h>
#include <vector>
#include <string>
#include <functional>

#include "hsys_task.h"
#include "hsys_semaphore.h"
#include "hsys_logger.h"

#define __TAG__  "HS_TKRUN"

class hsys_taskrunner 
{
    public:
    using fp_app_run_t = std::function<void()>;
    static uint8_t task_count;
    const static uint8_t MAX_TASKS = 15;
    static hsys_taskrunner* task_table[MAX_TASKS];

    // Constructor
    hsys_taskrunner(
        const char * task_name,
        uint16_t stack_size,
        uint8_t priority,
        uint32_t idle_delay,
        const std::vector<fp_app_run_t>& processes,
        bool isContinous = false
    )
    :   stack_size(stack_size), 
        priority(priority), 
        idle_delay(idle_delay), 
        processes(processes),
        isContinous(isContinous)
    {
        strcpy(name, task_name);
        name[19] = 0;

        task_table[task_count] = this;
        task_count++;
    }

    static void init()
    {
        for(int i=0; i<task_count; i++)
        {
            task_table[i]->task_init();
        }
    }

    void task_init()
    {       
        // Create binary semaphore, initially empty (blocked)
        semaphore = hsys_semaphore_create(false);
        if(NULL == semaphore)
        {            
            LOG_MSG_DEBUG("Semaphore Create failed, TasK runner...");
        }

        LOG_MSG_DEBUG("Task runner created: %s", name);
        
        _task_handle = hsys_task_create
        (
            _task_entry_point,      // Task function
            name,        // Task name
            stack_size,           // Stack size
            this,                // Parameters
            priority             // Priority
        );
    }

    ~hsys_taskrunner() 
    {
        hsys_semaphore_delete(semaphore);
    }

    void wake() 
    {
        // LOG_MSG_DEBUG("%s Release Task...", name);
        hsys_semaphore_give(semaphore);  // Unblock the task
    }

    // Static trampoline to call wake()
    static void wake_trampoline(void* context) 
    {
        if (context) 
        {
            hsys_taskrunner* runner = static_cast<hsys_taskrunner*>(context);            
            // LOG_MSG_DEBUG("%s Waking...", runner->name);
            runner->wake();
        }
    }

    void print(void) 
    {
        LOG_MSG_DEBUG("%s", name);
    }

private:


    char name[20];
    uint16_t stack_size;
    uint8_t priority;
    uint32_t idle_delay;
    bool isContinous;
    std::vector<fp_app_run_t> processes;
    hsys_task_handle_t _task_handle;
    hsys_semaphore_handle_t semaphore;  // C-style semaphore handle

    // Static entry point to pass to RTOS
    static void _task_entry_point(void* params) 
    {
        // Cast back to the class instance and call member task function
        LOG_MSG_DEBUG("%s Task entry point...", static_cast<hsys_taskrunner*>(params)->name);
        static_cast<hsys_taskrunner*>(params)->run();
    }

    // Member function that runs the processes in a loop
    void run() {

        while (true) {
            
            // Wait for semaphore to be given (blocking)
            if(!isContinous){
                hsys_semaphore_take(semaphore);
            }
            // LOG_MSG_DEBUG("%s Running...", name);  
            
            for (auto& process : processes) {               

                if (process) {
                    // LOG_MSG_DEBUG("%s Process ", name);  
                    process();  // Call the process function
                }

                // Optional delay between processes
                if (idle_delay > 0) {
                    hsys_task_delay(idle_delay);
                }
            }
        }

        hsys_task_delete(_task_handle);
    }
};

uint8_t hsys_taskrunner::task_count = 0;
hsys_taskrunner* hsys_taskrunner::task_table[hsys_taskrunner::MAX_TASKS] = { nullptr };

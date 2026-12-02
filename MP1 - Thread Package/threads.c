#include "kernel/types.h"
#include "user/setjmp.h"
#include "user/threads.h"
#include "user/user.h"
#define NULL 0

static struct thread* current_thread = NULL;
static int id = 1;
static unsigned long cnt = 1;
static jmp_buf env_st;
// static jmp_buf env_tmp;

struct thread *thread_create(void (*f)(void *), void *arg){
    struct thread *t = (struct thread*) malloc(sizeof(struct thread));
    unsigned long new_stack_p;
    unsigned long new_stack;
    new_stack = (unsigned long) malloc(sizeof(unsigned long)*0x100);
    new_stack_p = new_stack +0x100*8-0x2*8;
    t->fp = f;
    t->arg = arg;
    t->ID  = id;
    t->buf_set = 0;
    t->taskStack = (struct task*) malloc(sizeof(struct task)*21);
    t->taskStackTop = 0;
    t->runningTask = 0;
    //t->cnt = 0;
    t->stack = (void*) new_stack;
    t->stack_p = (void*) new_stack_p;
    id++;
    //printf("thread %d created\n", t->ID);
    return t;
}

void thread_add_runqueue(struct thread *t){
    if(current_thread == NULL){
        current_thread = t;
        current_thread->next = current_thread;
        current_thread->previous = current_thread;
    }
    else{
        t->previous = current_thread->previous;
        current_thread->previous->next = t;
        current_thread->previous = t;
        t->next = current_thread;
    }
}
void thread_yield(void){
    //printf("called yield\n");
    if (setjmp(current_thread->env) == 0){
        schedule();
        dispatch();
    }
    else{
    //printf("reentrant thread %d: current task left: %d\n", current_thread->ID, current_thread->taskStackTop);
    while (current_thread->taskStackTop > 0 && current_thread->runningTask < current_thread->taskStack[current_thread->taskStackTop-1].id){
            //run the neweset task
            int i = current_thread->runningTask;
            current_thread->runningTask = current_thread->taskStack[current_thread->taskStackTop-1].id;
            current_thread->taskStackTop--;
            //printf("reentrant thread %d: running task %d, current task left: %d\n", current_thread->ID, current_thread->runningTask, current_thread->taskStackTop);
            current_thread->taskStack[current_thread->taskStackTop].fp(current_thread->taskStack[current_thread->taskStackTop].arg);
            current_thread->runningTask = i;
            
    }
    /*
    while (current_thread->taskStackTop > 0){
        current_thread->runningTask = current_thread->taskStack[current_thread->taskStackTop-1].id;
        current_thread->taskStackTop--;
        //printf("reentrant thread %d: running task %d, current task left: %d\n", current_thread->ID, current_thread->runningTask, current_thread->taskStackTop);
        current_thread->taskStack[current_thread->taskStackTop].fp(current_thread->taskStack[current_thread->taskStackTop].arg);
        //printf("reentrant thread %d: current task left: %d\n", current_thread->ID, current_thread->taskStackTop);
    }
    */
    }
        
    //printf("proceeding thread %d: current task left: %d\n", current_thread->ID, current_thread->taskStackTop);
    return;
    
}
void dispatch(void){
    if(current_thread == NULL) return;
    if(current_thread->buf_set == 0){
        if (setjmp(current_thread->env) == 0){
            //printf("thread %d: setjmp\n", current_thread->ID);
            current_thread->buf_set = 1;
            current_thread->env[0].sp = (unsigned long) current_thread->stack_p;
            longjmp(current_thread->env, 1);
            
        }
        //printf("thread %d: current task left: %d\n", current_thread->ID, current_thread->taskStackTop);
        while (current_thread->taskStackTop > 0 && current_thread->runningTask < current_thread->taskStack[current_thread->taskStackTop-1].id){
                //run the neweset task
                int i = current_thread->runningTask;
                current_thread->runningTask = current_thread->taskStack[current_thread->taskStackTop-1].id;
                //printf("thread %d: running task %d\n", current_thread->ID, current_thread->runningTask);
                current_thread->taskStackTop--;
                current_thread->taskStack[current_thread->taskStackTop].fp(current_thread->taskStack[current_thread->taskStackTop].arg);
                current_thread->runningTask = i;
                
        }
        /*
        while (current_thread->taskStackTop > 0){
            current_thread->runningTask = current_thread->taskStack[current_thread->taskStackTop-1].id;
            current_thread->taskStackTop--;
            //printf("a thread %d: running task %d\n", current_thread->ID, current_thread->runningTask);
            current_thread->taskStack[current_thread->taskStackTop].fp(current_thread->taskStack[current_thread->taskStackTop].arg);
        }
        */
        //printf("no more tasks for thread %d\n", current_thread->ID);
        current_thread->fp(current_thread->arg);
        thread_exit();
    }
    else{
    
    longjmp(current_thread->env, 1);
    //printf("dispatched thread %d\n", current_thread->ID);
    thread_exit();
    }
    
}
void schedule(void){
    //printf("schedule for %d\n", current_thread->ID);
    current_thread = current_thread->next;
}
void thread_exit(void){
    if(current_thread->next != current_thread){
        struct thread* t;
        t = current_thread->next;
        current_thread->previous->next = current_thread->next;
        current_thread->next->previous = current_thread->previous;
        //printf("thread %d exited\n", current_thread->ID);
        //Free its stack and the entire thread structure
        free(current_thread->stack);
        free(current_thread->taskStack);
        free(current_thread);
        current_thread = t;
        //schedule();
        dispatch();
    }
    else{
        //printf("final thread %d exited\n", current_thread->ID);
        free(current_thread->stack);
        free(current_thread->taskStack);
        free(current_thread);
        current_thread = NULL;
        longjmp(env_st, 1);

    }
}
void thread_start_threading(void){
    // TODO
    if (setjmp(env_st) == 0){
        dispatch();
    }
    

}

// part 2
void thread_assign_task(struct thread *t, void (*f)(void *), void *arg){
    // TODO
    t->taskStack[t->taskStackTop].fp = f;
    t->taskStack[t->taskStackTop].arg = arg;
    t->taskStack[t->taskStackTop].id = cnt;
    cnt++;
    t->taskStackTop++;
    //printf("========tasktop %d\n", t->taskStackTop); 
    //printf("task #%d assigned to thread #%d\n", cnt-1, t->ID);

}

#include "kernel/types.h"
#include "user/user.h"
#include "user/list.h"
#include "user/threads.h"
#include "user/threads_sched.h"

#define NULL 0

/* default scheduling algorithm */
struct threads_sched_result schedule_default(struct threads_sched_args args)
{
    struct thread *thread_with_smallest_id = NULL;
    struct thread *th = NULL;
    list_for_each_entry(th, args.run_queue, thread_list) {
        if (thread_with_smallest_id == NULL || th->ID < thread_with_smallest_id->ID)
            thread_with_smallest_id = th;
    }

    struct threads_sched_result r;
    if (thread_with_smallest_id != NULL) {
        r.scheduled_thread_list_member = &thread_with_smallest_id->thread_list;
        r.allocated_time = thread_with_smallest_id->remaining_time;
    } else {
        r.scheduled_thread_list_member = args.run_queue;
        r.allocated_time = 1;
    }

    return r;
}

/* MP3 Part 1 - Non-Real-Time Scheduling */
/* Weighted-Round-Robin Scheduling */
struct threads_sched_result schedule_wrr(struct threads_sched_args args)
{
    //printf("entering wrr\n");
    struct thread *th = NULL;
    struct thread *chosen = NULL;
    list_for_each_entry(th, args.run_queue, thread_list) {
        chosen = th;
        break;
    }
    
    struct threads_sched_result r;
    
    //printf("highest_weight_thread: %d\n", highest_weight_thread->ID);
    if (chosen != NULL) {
        r.scheduled_thread_list_member = &chosen->thread_list;
        r.allocated_time = (chosen->remaining_time > chosen->weight*args.time_quantum) ? chosen->weight*args.time_quantum : chosen->remaining_time;
        
    } else {
        int next_time = 100000000;  
        struct release_queue_entry *rqe = NULL;
        list_for_each_entry(rqe, args.release_queue, thread_list) {
            if (rqe->release_time - args.current_time < next_time) {
                next_time = rqe->release_time - args.current_time;
            }
        }
        r.scheduled_thread_list_member = args.run_queue;
        r.allocated_time = next_time;
    }
    return r;
}

/* Shortest-Job-First Scheduling */
struct threads_sched_result schedule_sjf(struct threads_sched_args args)
{
    struct thread *th = NULL;
    struct thread *shortest = NULL;
    //int dl=9999999;
    list_for_each_entry(th, args.run_queue, thread_list) {
        if (shortest == NULL || th->remaining_time < shortest->remaining_time) {
            shortest = th;
            //dl=shortest->remaining_time;
            //printf("shortest: %d: %d\n", shortest->ID, shortest->remaining_time);
        }
    }
    //printf("current time: %d\n", args.current_time);
    //printf("shortest: %d\n", shortest->ID);
    //printf("dl=%d\n", dl);
    

    struct threads_sched_result r;
    // TODO: implement the shortest-job-first scheduling algorithm
    if (shortest != NULL) {
        r.scheduled_thread_list_member = &shortest->thread_list;
        //printf("current deadline: %d\n", shortest->current_deadline);
        r.allocated_time = shortest->remaining_time;
        // need preemption
        //printf("alloc %d\n", r.allocated_time);
        struct release_queue_entry *rqe;
        struct release_queue_entry *coming = NULL;
        int next_release_time = 99999999;
        int newdl = 1000000;
        list_for_each_entry(rqe, args.release_queue, thread_list) {
            newdl = rqe->thrd->processing_time;
            if (rqe->release_time < args.current_time + r.allocated_time){
                int dlthen = shortest->remaining_time-(rqe->release_time-args.current_time);
                if (newdl < dlthen || (newdl == dlthen && rqe->thrd->ID < shortest->ID)) {
                    if (rqe->release_time < next_release_time || (rqe->release_time == next_release_time && rqe->thrd->ID < coming->thrd->ID)) {
                        next_release_time = rqe->release_time;
                        coming = rqe;
                        //printf("find %d\n", rqe->thrd->ID);
                    }
                }
            }
        }

        if (next_release_time < args.current_time + r.allocated_time) {
            r.allocated_time = next_release_time - args.current_time;
            //printf("preempted\n");
        }
        

        
    }else {
        int next_time = 100000000;  
        struct release_queue_entry *rqe = NULL;
        list_for_each_entry(rqe, args.release_queue, thread_list) {
            if (rqe->release_time - args.current_time < next_time) {
                next_time = rqe->release_time - args.current_time;
            }
        }
        r.scheduled_thread_list_member = args.run_queue;
        r.allocated_time = next_time;
    }
    //printf("time: %d\n", r.allocated_time);
    //printf("chosen: %d\n", shortest->ID);
    return r;
}

/* MP3 Part 2 - Real-Time Scheduling*/
/* Least-Slack-Time Scheduling */
struct threads_sched_result schedule_lst(struct threads_sched_args args)
{
    struct thread *th = NULL;
    struct thread *shortest = NULL;
    struct thread *missed = NULL;
    //check if there is missed deadline in the run_queue
    list_for_each_entry(th, args.run_queue, thread_list) {
        if (args.current_time >= th->current_deadline && (missed == NULL || th->ID < missed->ID)) {
            missed = th;
        }
    }
    if (missed != NULL) {
        struct threads_sched_result r;
        r.scheduled_thread_list_member = &missed->thread_list;
        r.allocated_time = 0;
        //printf("missed\n");
        return r;
    }


    int slack = 1000000;
    list_for_each_entry(th, args.run_queue, thread_list) {
        int curslack = th->current_deadline - (args.current_time + th->remaining_time);
        if (shortest == NULL || curslack < slack || (curslack == slack && th->ID < shortest->ID)) {
            shortest = th;
            slack = curslack;
        }
    }


    struct threads_sched_result r;
    



    // TODO: implement the least-slack-time scheduling algorithm
    if (shortest != NULL) {
        r.scheduled_thread_list_member = &shortest->thread_list;
        //printf("current deadline: %d\n", shortest->current_deadline);
        r.allocated_time = (args.current_time + shortest->remaining_time > shortest->current_deadline) ? shortest->current_deadline-args.current_time : shortest->remaining_time;
        // need preemption
        struct release_queue_entry *rqe;
        struct release_queue_entry *coming = NULL;
        int next_release_time = 99999999;
        int newslack = 1000000;
        list_for_each_entry(rqe, args.release_queue, thread_list) {
            newslack = rqe->thrd->deadline - ( rqe->thrd->processing_time);
            if (rqe->release_time < args.current_time + r.allocated_time){
                if (rqe->release_time < next_release_time || (rqe->release_time == next_release_time && rqe->thrd->ID < coming->thrd->ID)) {
                    if (newslack < slack || (newslack == slack && rqe->thrd->ID < shortest->ID)) {
                        next_release_time = rqe->release_time;
                        coming = rqe;
                    }
                }
            }
        }

        if (next_release_time < args.current_time + r.allocated_time) {
            r.allocated_time = next_release_time - args.current_time;
            //printf("preempted\n");
        }
        

        
    } else {
        // Calculate the time until the next thread needs to be scheduled
        int next_time = 100000000;  
        struct release_queue_entry *rqe = NULL;
        list_for_each_entry(rqe, args.release_queue, thread_list) {
            if (rqe->release_time - args.current_time < next_time) {
                next_time = rqe->release_time - args.current_time;
            }
        }
        r.scheduled_thread_list_member = args.run_queue;
        r.allocated_time = next_time;
    }
    return r;
}


/* Deadline-Monotonic Scheduling */
struct threads_sched_result schedule_dm(struct threads_sched_args args)
{
    struct thread *th = NULL;
    struct thread *shortest = NULL;
    struct thread *missed = NULL;
    //check if there is missed deadline in the run_queue
    list_for_each_entry(th, args.run_queue, thread_list) {
        if (args.current_time >= th->current_deadline && (missed == NULL || th->ID < missed->ID)) {
            missed = th;
        }
    }
    if (missed != NULL) {
        struct threads_sched_result r;
        r.scheduled_thread_list_member = &missed->thread_list;
        r.allocated_time = 0;
        //printf("missed\n");
        return r;
    }


    int mindl = 1000000;
    list_for_each_entry(th, args.run_queue, thread_list) {
        if (shortest == NULL || th->deadline < mindl || (th->deadline == mindl && th->ID < shortest->ID)) {
            shortest = th;
            mindl = th->deadline;
        }
    }




    struct threads_sched_result r;


    if (shortest != NULL) {
        r.scheduled_thread_list_member = &shortest->thread_list;
        //printf("current deadline: %d\n", shortest->current_deadline);
        r.allocated_time = (args.current_time + shortest->remaining_time > shortest->current_deadline) ? shortest->current_deadline-args.current_time : shortest->remaining_time;
        // need preemption
        struct release_queue_entry *rqe;
        struct release_queue_entry *coming = NULL;
        int next_release_time = 99999999;
        int newmindl = 1000000;
        list_for_each_entry(rqe, args.release_queue, thread_list) {
            newmindl = rqe->thrd->deadline;
            if (newmindl < mindl || (newmindl == mindl && rqe->thrd->ID < shortest->ID)) {
                if (rqe->release_time < next_release_time || (rqe->release_time == next_release_time && rqe->thrd->ID < coming->thrd->ID)) {
                    next_release_time = rqe->release_time;
                    coming = rqe;
                }
            }
        }

        if (next_release_time < args.current_time + r.allocated_time) {
            r.allocated_time = next_release_time - args.current_time;
            //printf("preempted\n");
        }
        

        
    } else {
        // Calculate the time until the next thread needs to be scheduled
        int next_time = 100000000;  
        struct release_queue_entry *rqe = NULL;
        list_for_each_entry(rqe, args.release_queue, thread_list) {
            if (rqe->release_time - args.current_time < next_time) {
                next_time = rqe->release_time - args.current_time;
            }
        }
        r.scheduled_thread_list_member = args.run_queue;
        r.allocated_time = next_time;
    }
    return r;

    
}

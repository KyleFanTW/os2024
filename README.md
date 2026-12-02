# Operating Systems — Spring 2024

My machine problems (MPs) for CSIE3310 Operating Systems at National Taiwan University, Spring 2024. All MPs are built on [xv6-riscv](https://github.com/mit-pdos/xv6-riscv), MIT's teaching Unix, and run in the course's Docker + QEMU environment.

Each folder holds my final submission and the assignment handout (`MPx.pdf`). For MP0, MP1 and MP3 only the files I wrote or changed were submitted, so they need to be dropped into the course's starter code to build. MP2 and MP4 include the full modified xv6 tree.

| MP | Topic | What I implemented |
|----|-------|--------------------|
| [MP0](./MP0%20-%20xv6%20Setup) | xv6 Setup | Environment setup and an `mp0` user program that walks a directory tree and counts directories and files matching a key |
| [MP1](./MP1%20-%20Thread%20Package) | Thread Package | A user-level cooperative thread library built on `setjmp`/`longjmp`: run queue, `thread_yield`, `dispatch`, `schedule`, `thread_exit`, and per-thread task assignment |
| [MP2](./MP2%20-%20Virtual%20Memory,%20Swapping%20and%20Page%20Replacement) | Virtual Memory, Swapping and Page Replacement | Page-table printing, page-fault handling, swapping pages out/in, `madvise` and page pinning, and FIFO and LRU page replacement in the kernel |
| [MP3](./MP3%20-%20Scheduling) | Scheduling | Schedulers for a threading library: Weighted Round-Robin and Shortest-Job-First (preemptive), Least-Slack-Time and Deadline-Monotonic (real-time, periodic tasks) |
| [MP4](./MP4%20-%20File%20System) | File System | Larger maximum file size via additional indirect and doubly-indirect blocks, symbolic links (`symlink`, `O_NOFOLLOW`), and a `revreadlink` system call |

## Structure

```
.
├── MP0 - xv6 Setup/             mp0.c, Makefile
├── MP1 - Thread Package/        threads.c, threads.h
├── MP2 - Virtual Memory, .../   xv6/ (kernel, user, mkfs)
├── MP3 - Scheduling/            user/threads_sched.c
└── MP4 - File System/           xv6/ (kernel, user, mkfs)
```

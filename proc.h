#ifndef PROC_H
#define PROC_H

#define PROC_COUNT 3

struct trap_frame;

struct process {
    unsigned int pid;
    const char *name;
    /* Para o processo corrente, frame e PC são apenas valores históricos. */
    struct trap_frame *frame;
    unsigned long last_sepc;
};

void proc_init(void);
struct trap_frame *proc_schedule(struct trap_frame *frame);

unsigned int proc_snapshot(struct process snapshot[PROC_COUNT]);

#endif

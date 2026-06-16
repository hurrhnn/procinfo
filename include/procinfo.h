#ifndef PROCINFO_H
#define PROCINFO_H

#define DEVICE_NAME "procinfo"
#define IOCTL_GET_PROC_INFO _IOR('p', 1, struct proc_info)

typedef int _pid_t;
typedef unsigned int _uid_t;

struct proc_info {
    _pid_t pid;
    _uid_t uid;
    unsigned long cpu_usage;
    unsigned long memory_usage;
    unsigned long long elapsed_time;
};


#endif //PROCINFO_H

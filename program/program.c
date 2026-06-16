#include "procinfo.h"

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int fd;
    struct proc_info info;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <pid>\n", argv[0]);
        return 1;
    }

    info.pid = (int) strtol(argv[1], NULL, 10);

    fd = open("/dev/procinfo", O_RDONLY);
    if (fd < 0) {
        perror("Failed to open the device");
        return errno;
    }

    if (ioctl(fd, IOCTL_GET_PROC_INFO, &info) == -1) {
        perror("ioctl error");
        return errno;
    }

    printf("PID: %d\n", info.pid);
    printf("UID: %d\n", info.uid);
    printf("CPU: %lf\n", (double) info.cpu_usage / 1024 / 1024);
    printf("MEM: %luKB\n", info.memory_usage);
    printf("TIME: %llu Secs\n", info.elapsed_time);

    close(fd);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>

#define INIT_VAL 50

int main(int argc, char* argv[]) {
    int fd, zero_times = 0;
    long lines = 0, i = 0, val = INIT_VAL;
    char *end;
    const char *data, *filename = "./input.txt";
    struct stat st;
    if (argc == 2)
        filename = argv[1];

    // Get file descriptor
    if ((fd = open(filename, O_RDONLY)) == -1) {
        perror("open");
        return 1;
    }

    // Collect file size stat
    fstat(fd, &st);

    // Memory mapping file
    if ((data = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0)) == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    // Single threaded
    end = (char*) data;
    while (end[i]) {
        if (end[i] == 'R') val -= strtol(end+(i+1), &end, 10);
        else if (end[i] == 'L') val += strtol(end+(i+1), &end, 10);
        else {i++; continue;}
        if ((val % 100) == 0) zero_times++;
        i=1;
    }

    printf("%d\n", zero_times);

    // Unmap and close descriptor
    munmap((void*)data, st.st_size);
    close(fd);
    return 0;
}

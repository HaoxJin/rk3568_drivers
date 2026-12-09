#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[])
{
    int fd, ret;
    char readbuf[100] = {0};
    char writebuf[] = "Data from user App!\n";

    if (argc != 3){
        printf("Usage: %s <dev_path> <1:read | 2:write>\n", argv[0]);
        return -1;
    }

    fd = open(argv[1], O_RDWR);
    if (fd < 0) {
        printf("Can't open file %s\n", argv[1]);
        return -1;
    }

    if (atoi(argv[2]) == 1) {
        ret = read(fd, readbuf, sizeof(readbuf) - 1);
        if (ret < 0) {
            printf("Read failed!\n");
        } else {
            printf("App read (%d bytes): %s", ret, readbuf);
        }
    } else if (atoi(argv[2]) == 2) {
        ret = write(fd, writebuf, strlen(writebuf));
        if (ret < 0) {
            printf("Write failed!\n");
        } else {
            printf("App write (%d bytes) ok!\n", ret);
        }
    } else {
        printf("Invalid mode! Use 1 (read) or 2 (write). \n");
    }

    close(fd);
    return 0;
}
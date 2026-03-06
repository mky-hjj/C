#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(void){

    int fd1, fd2;
    int ret = 0;
    char buffer[1024];

    fd1 = open("./src_file", O_RDONLY);
    if(-1 == fd1) {
        printf("open fd1 failed!, fd1 = %d\n", fd1);
        return fd1;
    } else {
        printf("open fd1 success!, fd1 = %d\n", fd1);
    }

    fd2 = open("./dest_file",O_WRONLY | O_CREAT, S_IRWXU | S_IRGRP);
    if(-1 == fd2) {
        printf("open fd2 failed!, fd2 = %d\n", fd2);
        goto err1;
    } else {
        printf("open fd2 success!, fd2 = %d\n", fd2);
    }

    ret = lseek(fd1, 500, SEEK_SET);
    if(-1 == ret) {
        printf("lseek failed!, ret = %d\n", ret);
        goto err2;
    } else {
        printf("lseek success!, ret = %d\n", ret);
    }

    ret = read(fd1, buffer, sizeof(buffer));
    if(-1 == ret) {
        printf("read failed!, ret = %d\n", ret);
        goto err2;
    } else {
        printf("read success!, ret = %d\n", ret);
    }

    ret = lseek(fd2, 0, SEEK_SET);
    if(-1 == ret) {
        printf("lseek failed!, ret = %d\n", ret);
        goto err2;
    } else {
        printf("lseek success!, ret = %d\n", ret);
    }

    ret = write(fd2, buffer, ret);
    if(-1 == ret) {
        printf("write failed!, ret = %d\n", ret);
        goto err2;
    } else {
        printf("write success!, ret = %d\n", ret);
    }

    printf("OK: test success!\n");
    ret = 0;

err2:
    close(fd2);
err1:
    close(fd1);

    return ret;
}
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(void) 
{
    char buffer[1024];
    int fd1, fd2;
    int ret;

    fd1 = open("./quec_close_thermal-core.sh", O_RDONLY);
    if(-1 == fd1) {
        printf("open fd1 failed!, fd1 = %d\n", fd1);
        return fd1;
    } else {
        printf("open fd1 success!, fd1 = %d\n", fd1);
    }


    fd2 = open("./dest_file",O_WRONLY | O_CREAT, 644);
    if(-1 == fd2) { 
        printf("open fd2 failed!, fd2 = %d\n", fd2);
        return fd2;
        goto out1;
    } else {
        printf("open fd2 success!, fd2 = %d\n", fd2);
    }   

    ret = read(fd1, buffer, sizeof(buffer));
    if(-1 == ret) {
        printf("read failed!, ret = %d\n", ret);
        goto out2;
    } else {
        printf("read success!, ret = %d\n", ret);
    }

    ret = write(fd2, buffer, ret);
    if(-1 == ret) {
        printf("write failed!, ret = %d\n", ret);
        goto out2;
    } else {
        printf("write success!, ret = %d\n", ret);
    }

    ret = 0;

out2:
    close(fd2);
out1:   
    close(fd1);

    return ret;
}
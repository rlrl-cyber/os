#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main()
{
    char roll[20];
    char result[100];

    printf("Enter roll number: ");
    scanf("%s", roll);

    int fd1 = open("request_fifo", O_WRONLY);
    int fd2 = open("response_fifo", O_RDONLY);

    write(fd1, roll, sizeof(roll));

    read(fd2, result, sizeof(result));

    printf("Result: %s\n", result);

    close(fd1);
    close(fd2);

    return 0;
}

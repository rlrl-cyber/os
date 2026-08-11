#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main()
{
    char roll[20];
    char result[100];

    mkfifo("request_fifo", 0666);
    mkfifo("response_fifo", 0666);

    int fd1 = open("request_fifo", O_RDONLY);
    int fd2 = open("response_fifo", O_WRONLY);

    read(fd1, roll, sizeof(roll));

    if (strcmp(roll, "101") == 0)
        strcpy(result, "Ali: 85 marks");
    else if (strcmp(roll, "102") == 0)
        strcpy(result, "Ahmed: 78 marks");
    else if (strcmp(roll, "103") == 0)
        strcpy(result, "Usman: 91 marks");
    else
        strcpy(result, "Student not found");

    write(fd2, result, strlen(result) + 1);

    close(fd1);
    close(fd2);

    unlink("request_fifo");
    unlink("response_fifo");

    return 0;
}

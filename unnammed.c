#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int pipe1[2];
    int pipe2[2];

    int numbers[10] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    int sum;
    float average;

    pipe(pipe1);
    pipe(pipe2);

    pid_t pid = fork();

    if (pid < 0)
    {
        printf("fork failed\n");
        return 1;
    }

    if (pid > 0)
    {
        close(pipe1[0]);
        close(pipe2[1]);

        write(pipe1[1], numbers, sizeof(numbers));

        read(pipe2[0], &sum, sizeof(sum));
        read(pipe2[0], &average, sizeof(average));

        printf("Parent received:\n");
        printf("Sum = %d\n", sum);
        printf("Average = %.2f\n", average);

        close(pipe1[1]);
        close(pipe2[0]);

        wait(NULL);
    }
    else
    {
        close(pipe1[1]);
        close(pipe2[0]);

        read(pipe1[0], numbers, sizeof(numbers));

        sum = 0;

        for (int i = 0; i < 10; i++)
            sum += numbers[i];

        average = sum / 10.0;

        write(pipe2[1], &sum, sizeof(sum));
        write(pipe2[1], &average, sizeof(average));

        close(pipe1[0]);
        close(pipe2[1]);
    }

    return 0;
}

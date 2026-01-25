/*Simple shell for CIS 452 Lab 2*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>

int main() {
    char inptr [100];

    while(1){
        printf("Enter a command: ");
        fgets(inptr, sizeof(inptr), stdin);

        // fgets includes newline, needs removed
        size_t len = strlen(inptr);
        if (len > 0 && inptr[len - 1] == '\n') {
            inptr[len - 1] = '\0';
        }

        // Check if user entered "quit"
        if (strcmp(inptr, "quit") == 0) {
            break;
        }

        // Tokenize
        char* word_1 = strtok(inptr, " ");
        char* word_2 = strtok(NULL, " ");

        // Child process
        pid_t pid = fork();

        if (pid == 0) {
            if(execvp(word_1, &word_1) < 0) {
                perror("exec failed");
                exit(1);
            }
        }

        // Collect resource usage statistics and print
        else {
            int status;
            wait(&status);

            struct rusage usage;
            getrusage(RUSAGE_CHILDREN, &usage);

            printf("User CPU time: %ld.%06ld seconds\n",
                   (long)usage.ru_utime.tv_sec, (long)usage.ru_utime.tv_usec);
            printf("Involuntary context switches: %ld\n",
                   (long)usage.ru_nivcsw);
        }
    }
    return 0;
}
//         //fgets(inptr, sizeof(inptr), stdin);
//         int ret = EOF + 1;
//         while(ret != EOF) {
//                 // user input
//                 char inptr [100];
//                 fgets(inptr, sizeof(inptr), stdin);

//                 // breaking input into two tokens
//                 char* word_1 = strtok (inptr, " ");
//                 char* word_2 = strtok (NULL, " ");
//                 printf("%s\n", word_1);
//                 printf("%s\n", word_2);

//                 // get ctr+D/EOF signal
//                 double finish;
//                 ret = scanf("%lf\n", &finish);

//         }// while

// } //main


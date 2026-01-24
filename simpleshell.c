/*Simple shell for CIS 452 Lab 2*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main() {
        //char inptr [100];
        //fgets(inptr, sizeof(inptr), stdin);
        int ret = EOF + 1;
        while(ret != EOF) {
                // user input
                char inptr [100];
                fgets(inptr, sizeof(inptr), stdin);

                // breaking input into two tokens
                char* word_1 = strtok (inptr, " ");
                char* word_2 = strtok (NULL, " ");
                printf("%s\n", word_1);
                printf("%s\n", word_2);

                // get ctr+D/EOF signal
                double finish;
                ret = scanf("%lf\n", &finish);

        }// while

} //main


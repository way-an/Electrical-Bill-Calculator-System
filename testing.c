# include <stdio.h>
# include <conio.h>
# include <stdlib.h>

# define RESET "\033[0m"
# define GRAY  "\033[0;90m"

int main() {
    char name[10][50] = {0}, choice = 'Y';
    float score[10] = {0}, max = 0, min = 0, avg = 0, totalScore = 0;
    int i = 0, j = 0, h = 0, l = 0, bonus = 0;

    while ( choice == 'Y' || choice == 'y' ){
        printf("Enter Player Nickname : ");
        scanf("%s", name[i]);
        printf("Enter Game Score : ");
        scanf("%f", &score[i]);
        totalScore += score[i];
        printf("Add another player? (Y-yes, N-no): ");
        scanf("%s", &choice);
        printf("\n");
        i++;
    }

    max = score[0];
    min = score[0];
    avg = totalScore / (float)i;

    for(j = 0; j < i; j++) {
        if (score[j] > max) {
            max = score[j];
            h = j;
        } else if (score[j] < min) {
            min = score[j];
            l = j;
        }
    }

    printf("\n\nResult\n");
    printf("-----------------\n\n");
    printf("Highest Score Player : %s    Score : %.2f\n", name[h], max);
    printf("Lowest Score Player : %s    Score : %.2f\n", name[l], min);
    printf("Number of Player : %d\n", i);
    printf("Average Score : %.2f\n", avg);


    printf("\n\nList of Player With Bonus Reward\n");
    printf("--------------------------------\n\n");
    for(j = 0; j < i; j++) {
        if (score[j] >= 1000) {
            printf("%s  %f\n", name[j], score[j]);
            bonus++;
        }
    }
    printf("\nTotal :  %d Players", bonus);

    printf(GRAY"\n\nPress any keys to return...\n\n"RESET);
    getch();
}
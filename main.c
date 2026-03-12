#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 20
#define MAX_TARGETS 10

typedef struct {
    char name[MAX_CHARS];
    int n_arrows;                // mida array targets
    float targets[MAX_TARGETS];  // de 1 a 10, -1 out
} Participant;


float calculateAverage(Participant participant, float* highest_target, float* lowest_target) {
    float sum = 0;
    int valid_count = 0;
    *highest_target = -1.0;
    *lowest_target = 11.0;

    for (int i = 0; i < participant.n_arrows; i++) {
        if (participant.targets[i] != -1) { 
            if (participant.targets[i] > *highest_target) *highest_target = participant.targets[i];
            if (participant.targets[i] < *lowest_target) *lowest_target = participant.targets[i];
            sum += participant.targets[i];
            valid_count++;
        }
    }

    return (sum - *highest_target - *lowest_target) / (valid_count - 2);
}

int main() {
    int parti = 0;
    int i = 0;
    int j = 0;
    int k = 0;
    char trash = ' ';
    Participant* participantPointer = NULL;
    float* targetsPointer = NULL;

    float high, low, avg;
    float best_avg = -1.0;
    int winner_idx = 0;

    printf("How many participants are there? ");
    scanf("%d", &parti);

    participantPointer = (Participant*)malloc(sizeof(Participant) * parti);

    if (participantPointer != NULL) {
        for (i = 0; i < parti; i++) {
            scanf("%c", &trash);
            printf("\n");
            printf("[P%d] Name: ", i + 1);  
            fgets(participantPointer[i].name, MAX_CHARS, stdin);
            participantPointer[i].name[strlen(participantPointer[i].name) - 1] = '\0';

            printf("[P%d] Fired arrows: ", i + 1);  
            scanf("%d", &participantPointer[i].n_arrows);

            targetsPointer = (float*)malloc(sizeof(float) * participantPointer[i].n_arrows);

            if (targetsPointer != NULL) {
                for (j = 0; j < participantPointer[i].n_arrows; j++) {
                    printf("[P%d] [SHOT %d] Target points: ", i + 1, j + 1); 
                    scanf("%f", &targetsPointer[j]);
                }

                for (k = 0; k < participantPointer[i].n_arrows; k++) {
                    participantPointer[i].targets[k] = targetsPointer[k];
                }
                free(targetsPointer);  
                targetsPointer = NULL;
            }
        }

        printf("\n");

        for (i = 0; i < parti; i++) {
            avg = calculateAverage(participantPointer[i], &high, &low);

            printf("%s scored %.2f points on average, excluding %.2f (H) and %.2f (L).\n",participantPointer[i].name, avg, high, low);

            if (avg > best_avg) {
                best_avg = avg;
                winner_idx = i;
            }
        }

        printf("The winner is %s!\n", participantPointer[winner_idx].name);

        free(participantPointer);
        participantPointer = NULL;
    }

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
int main(){
    int n,m,moyenne;
    int sum=0;
    int cpt=0;
    printf("give the number of students:");
    scanf("%d",&n);
    printf("give the number of subjects:");
    scanf("%d",&m); 
    float**score = (float**)malloc(n*sizeof(float*));
    if(score == NULL){
        printf("Memory allocation failed\n");
        return 1;
    }
    for(int i=0;i<n;i++){
        score[i]=(float*)malloc(m*sizeof(float));
        if(score[i]==NULL){
            printf("memory allocation failed\n");
            return 1;
        }
    }
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            score[i][j] = (float)(rand() % 101);
        }
    }
        printf("\nScore Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("Participant %d: ", i + 1);
        for (int j = 0; j < m; j++) {
            printf("%10.1f ", score[i][j]);
        }
        printf("\n");
    }
float* averages = (float*)malloc(n * sizeof(float));
    for (int i = 0; i < n; i++) {
        float sum = 0;
        for (int j = 0; j < m; j++) {
            sum += score[i][j];
        }
        averages[i] = sum / m;
    }
    int* indices = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) indices[i] = i;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (averages[indices[j]] < averages[indices[j + 1]]) {
                int temp = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temp;
            }
        }
    }

    printf("\nTop 3 Participants:\n");
    for (int i = 0; i < (n < 3 ? n : 3); i++) {
        int idx = indices[i];
        printf("Participant %d - Average: %.2f\n", idx + 1, averages[idx]);
    }

    printf("\nBottom 3 Participants:\n");
    for (int i = n - 1; i >= (n - 3 < 0 ? 0 : n - 3); i--) {
        int idx = indices[i];
        printf("Participant %d - Average: %.2f\n", idx + 1, averages[idx]);
    }
    for (int i = 0; i < n; i++) {
        free(score[i]);
    }
    free(score);
    free(averages);
    free(indices);
    system("pause");
    return 0;
}
#include <stdio.h>

struct Aluno {
    int m;
    char nome[50];
    float n1, n2, media;
};

float calcularMedia(float n1, float n2){
    return (n1 + n2) / 2;
}

int main(){

    struct Aluno aluno[10];
    float soma = 0, mediaG;
    int maior = 0, menor = 0, acima = 0;

    for(int i = 0; i < 10; i++){
        printf("\nAluno %d", i + 1);

        printf("Matricula: ");
        scanf("%d", &aluno[i].m);

        printf("Nome: ");
        scanf(" %[^\n]", aluno[i].nome);

        printf("Nota 1: ");
        scanf("%f", &aluno[i].n1);

        printf("Nota 2: ");
        scanf("%f", &aluno[i].n2);

        aluno[i].media = calcularMedia(aluno[i].n1, aluno[i].n2);

        soma = soma + aluno[i].media;
    }

    mediaG = soma / 10;

    for(int i = 0; i < 10; i++){
        if (aluno[i].media > aluno[maior].media){
            maior = i;
        }

        if(aluno[i].media < aluno[menor].media){
            menor = i;
        }

        if(aluno[i].media > mediaG){
            acima++;
        }
    }

    printf("\n--- RESULTADO DOS ALUNOS ---\n");

    for(int i = 0; i < 10; i++){
        printf("\nNome: %s", aluno[i].nome);
        printf("\nMedia: %.2f", aluno[i].media);

        if (aluno[i].media >= 6) {
            printf("\nSituacao: Aprovado");
        } else {
            printf("\nSituacao: Reprovado");
        }
    }

    printf("\nMedia geral da turma: %.2f", mediaG);

    printf("\nAluno com maior media: %s (%.2f)",
           aluno[maior].nome, aluno[maior].media);

    printf("\nAluno com menor media: %s (%.2f)",
           aluno[menor].nome, aluno[menor].media);

    printf("\nAlunos acima da media geral: %d", acima);

    return 0;
}
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PACIENTES 20

int main() {
    int codigo[MAX_PACIENTES];
    char nome[MAX_PACIENTES][50];
    int idade[MAX_PACIENTES];
    float peso[MAX_PACIENTES];
    char tipo_sanguineo[MAX_PACIENTES][4];
    char estado[MAX_PACIENTES][50];


    int total = 0;
    int opcao;
    int i, j;
    int codigo_busca;
    int encontrado;
    int codigo_repetido;

    do{

        system("cls");

        printf("\n====================================\n");
        printf("      SISTEMA DE PACIENTES\n");
        printf("====================================\n");
        printf("1 - Cadastrar paciente\n");
        printf("2 - Consultar paciente\n");
        printf("3 - Listar pacientes\n");
        printf("4 - Alterar paciente\n");
        printf("5 - Excluir paciente\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        system("cls");

        switch(opcao){

            case 1:
                printf("\n--- CADASTRAR PACIENTE ---\n");

                if(total >= MAX_PACIENTES){
                    printf("Limite maximo de cadastros atingido.\n");
                    break;
                }

                printf("Codigo: ");
                scanf("%d", &codigo[total]);

                codigo_repetido = 0;

                for(i = 0; i < total; i++){
                    if (codigo[i] == codigo[total]){
                        codigo_repetido = 1;
                        break;
                    }
                }
                if(codigo_repetido){
                    printf("Ja existe um paciente com esse codigo.\n Tente novamente.\n");
                    break;
                }

                printf("Nome: ");
                scanf(" %s", nome[total]);

                printf("Idade: ");
                scanf("%d", &idade[total]);

                printf("Peso: ");
                scanf("%f", &peso[total]);

                printf("Tipo sanguineo: ");
                scanf("%3s", tipo_sanguineo[total]);

                printf("Estado do paciente: ");
                scanf("%s", estado[total]);

                total++;

                printf("Paciente cadastrado com sucesso!\n");
                
                system("pause");

                break;

            case 2:
                printf("\n--- CONSULTAR PACIENTE ---\n");

                if(total == 0){
                    printf("Nenhum paciente cadastrado.\n");
                    break;
                }

                printf("Digite o codigo do paciente: ");
                scanf("%d", &codigo_busca);

                encontrado = 0;

                for(i = 0; i < total; i++){
                    if (codigo[i] == codigo_busca){

                        printf("Codigo: %d\n", codigo[i]);
                        printf("Nome: %s\n", nome[i]);
                        printf("Idade: %d\n", idade[i]);
                        printf("Peso: %.2f kg\n", peso[i]);
                        printf("Tipo sanguineo: %s\n", tipo_sanguineo[i]);
                        printf("Estado do paciente: %s\n", estado[i]);

                        encontrado = 1;
                        break;
                    }
                }

                if(!encontrado){
                    printf("Paciente nao encontrado.\n");
                }

                system("pause");

                break;

            case 3:
                printf("\n--- LISTA DE PACIENTES ---\n");

                if (total == 0) {
                    printf("Nenhum paciente cadastrado.\n");
                    break;
                }

                for(i = 0; i < total; i++){

                    printf("\nPaciente %d\n", i + 1);
                    printf("Codigo: %d\n", codigo[i]);
                    printf("Nome: %s\n", nome[i]);
                    printf("Idade: %d\n", idade[i]);
                    printf("Peso: %.2f kg\n", peso[i]);
                    printf("Tipo sanguineo: %s\n", tipo_sanguineo[i]);
                    printf("Estado do paciente: %s\n", estado[i]);
                    printf("------------------------------------\n");
                }

                system("pause");

                break;

            case 4:
                printf("\n--- ALTERAR PACIENTE ---\n");

                if(total == 0){
                    printf("Nenhum paciente cadastrado.\n");
                    break;
                }

                printf("Digite o codigo do paciente: ");
                scanf("%d", &codigo_busca);

                encontrado = 0;

                for(i = 0; i < total; i++){
                    if (codigo[i] == codigo_busca) {
                        printf("\nPaciente encontrado: %s\n", nome[i]);

                        printf("Novo nome: ");
                        scanf(" %s", nome[i]);

                        printf("Nova idade: ");
                        scanf("%d", &idade[i]);

                        printf("Novo peso: ");
                        scanf("%f", &peso[i]);

                        printf("Novo tipo sanguineo: ");
                        scanf("%3s", tipo_sanguineo[i]);

                        printf("Novo estado do paciente: ");
                        scanf("%s", estado[i]);

                        printf("Paciente alterado com sucesso!\n");

                        encontrado = 1;
                        break;
                    }
                }

                if(!encontrado){
                    printf("Paciente nao encontrado.\n");
                }

                system("pause");

                break;

            case 5:
                printf("\n--- EXCLUIR PACIENTE ---\n");

                if(total == 0){
                    printf("Nenhum paciente cadastrado.\n");
                    break;
                }

                printf("Digite o codigo do paciente: ");
                scanf("%d", &codigo_busca);

                encontrado = 0;

                for(i = 0; i < total; i++){
                    if(codigo[i] == codigo_busca){

                        printf("Paciente %s", nome[i]);
                        encontrado = 1;

                        for(j = i; j < total - 1; j++){
                            codigo[j] = codigo[j + 1];
                            strcpy(nome[j], nome[j + 1]);
                            idade[j] = idade[j + 1];
                            peso[j] = peso[j + 1];
                            strcpy(tipo_sanguineo[j], tipo_sanguineo[j + 1]);
                            strcpy(estado[j], estado[j + 1]);
                        }

                        total--;

                        printf(" excluido com sucesso!\n");
                        break;
                    }
                }

                if(!encontrado){
                    printf("Nao foi possivel excluir. Paciente nao encontrado.\n");
                }

                system("pause");

                break;

            case 0:
                printf("\nSistema encerrado.\n");
                break;

            default:
                printf("\nOpcao invalida.\n");
        }
        
    } while(opcao != 0);

    return 0;
}
#include <stdio.h>

struct Data {
    int dia, mes, ano;
};

struct Paciente {
    int codigo;
    char nome[50];
};

struct Consulta {
    int codigoPaciente;
    struct Data data;
    char descricao[100];
};

int main() {

    struct Paciente paciente[15];
    struct Consulta consulta[30];

    int totalPacientes = 0, totalConsultas = 0;
    int opcao, codigo, encontrado;

    do {
        printf("\n--- SISTEMA DE CONSULTAS ---");
        printf("\n1 - Cadastrar paciente");
        printf("\n2 - Registrar consulta");
        printf("\n3 - Pesquisar consultas por paciente");
        printf("\n4 - Listar consultas por data");
        printf("\n5 - Consultas por paciente");
        printf("\n0 - Sair");
        printf("\nOpcao: ");
        scanf("%d", &opcao);

        switch(opcao) {

            case 1:
                if(totalPacientes < 15) {
                    printf("Codigo: ");
                    scanf("%d", &paciente[totalPacientes].codigo);

                    printf("Nome: ");
                    scanf(" %[^\n]", paciente[totalPacientes].nome);

                    totalPacientes++;

                    printf("\nPaciente cadastrado!");
                } else {
                    printf("\nLimite de pacientes atingido!");
                }
                break;

            case 2:
                if(totalConsultas < 30){
                    printf("Codigo do paciente: ");
                    scanf("%d", &codigo);

                    encontrado = 0;

                    for(int i = 0; i < totalPacientes; i++) {
                        if(paciente[i].codigo == codigo) {
                            encontrado = 1;
                        }
                    }

                    if(encontrado == 1){
                        consulta[totalConsultas].codigoPaciente = codigo;

                        printf("Dia: ");
                        scanf("%d", &consulta[totalConsultas].data.dia);

                        printf("Mes: ");
                        scanf("%d", &consulta[totalConsultas].data.mes);

                        printf("Ano: ");
                        scanf("%d", &consulta[totalConsultas].data.ano);

                        printf("Descricao: ");
                        scanf(" %[^\n]", consulta[totalConsultas].descricao);

                        totalConsultas++;

                        printf("\nConsulta registrada!");
                    } else {
                        printf("\nPaciente nao encontrado!");
                    }
                } else {
                    printf("\nLimite de consultas atingido!");
                }
                break;

            case 3:
                printf("Codigo do paciente: ");
                scanf("%d", &codigo);

                encontrado = 0;

                for(int i = 0; i < totalConsultas; i++){
                    if(consulta[i].codigoPaciente == codigo){
                        encontrado = 1;

                        printf("\nData: %02d/%02d/%04d\n",
                        consulta[i].data.dia,
                        consulta[i].data.mes,
                        consulta[i].data.ano);

                        printf("\nDescricao: %s", consulta[i].descricao);
                    }
                }

                if(encontrado == 0) {
                    printf("Nenhuma consulta encontrada!");
                }
                break;

            case 4:
                {
                    struct Data dataBusca;

                    printf("Dia: ");
                    scanf("%d", &dataBusca.dia);

                    printf("Mes: ");
                    scanf("%d", &dataBusca.mes);

                    printf("Ano: ");
                    scanf("%d", &dataBusca.ano);

                    encontrado = 0;

                    for(int i = 0; i < totalConsultas; i++){
                        if(consulta[i].data.dia == dataBusca.dia &&
                           consulta[i].data.mes == dataBusca.mes &&
                           consulta[i].data.ano == dataBusca.ano) {

                            encontrado = 1;

                            printf("\nCodigo do paciente: %d\n",
                            consulta[i].codigoPaciente);

                            printf("Descricao: %s\n",
                            consulta[i].descricao);
                        }
                    }

                    if(encontrado == 0){
                        printf("Nenhuma consulta nessa data!\n");
                    }
                }
                break;

            case 5:
                {
                    int maior = 0, posicao = 0;
                    int contagem[15] = {0};

                    for(int i = 0; i < totalConsultas; i++){
                        for(int j = 0; j < totalPacientes; j++){
                            if(consulta[i].codigoPaciente == paciente[j].codigo) {
                                contagem[j]++;
                            }
                        }
                    }

                    for(int i = 0; i < totalPacientes; i++){
                        printf("\nPaciente: %s\n", paciente[i].nome);
                        printf("Numero de consultas: %d\n", contagem[i]);

                        if(contagem[i] > maior) {
                            maior = contagem[i];
                            posicao = i;
                        }
                    }

                    if(totalPacientes > 0){
                        printf("\nPaciente com mais consultas: %s\n",
                        paciente[posicao].nome);

                        printf("Total: %d consultas\n", maior);
                    }
                }
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while(opcao != 0);

    return 0;
}
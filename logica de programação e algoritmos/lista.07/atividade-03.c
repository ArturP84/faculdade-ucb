#include <stdio.h>

struct Funcionario {
    int codigo;
    char nome[50];
    char cargo[30];
    float salario, horasExtras;
    float salarioBruto, salarioLiquido;
};

int main(){

    struct Funcionario f[8];
    float valorHora, valorExtra;
    float maiorSalario = 0, totalFolha = 0;
    int maior = 0;

    for(int i = 0; i < 8; i++){
        printf("\nFuncionario %d\n", i + 1);

        printf("Codigo: ");
        scanf("%d", &f[i].codigo);

        printf("Nome: ");
        scanf(" %[^\n]", f[i].nome);

        printf("Cargo: ");
        scanf(" %[^\n]", f[i].cargo);

        printf("Salario base: ");
        scanf("%f", &f[i].salario);

        printf("Horas extras: ");
        scanf("%f", &f[i].horasExtras);

        valorHora = f[i].salario / 160;
        valorExtra = valorHora * 1.5;

        f[i].salarioBruto = f[i].salario +
        (f[i].horasExtras * valorExtra);

        f[i].salarioLiquido = f[i].salarioBruto -
        (f[i].salarioBruto * 0.10);

        totalFolha = totalFolha + f[i].salarioLiquido;

        if(f[i].salarioLiquido > maiorSalario){
            maiorSalario = f[i].salarioLiquido;
            maior = i;
        }
    }

    printf("\n----- SALARIOS DOS FUNCIONARIOS -----\n");

    for(int i = 0; i < 8; i++){
        printf("\nNome: %s", f[i].nome);
        printf("\nCargo: %s", f[i].cargo);
        printf("\nSalario bruto: %.2f", f[i].salarioBruto);
        printf("\nSalario liquido: %.2f", f[i].salarioLiquido);
    }

    printf("\nFuncionario com maior salario: %s", f[maior].nome);
    printf("\nMaior salario liquido: %.2f", maiorSalario);
    printf("\nCusto total da folha: %.2f", totalFolha);

    return 0;
}
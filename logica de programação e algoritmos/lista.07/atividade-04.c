#include <stdio.h>

struct Produto{
    int codigo;
    char nome[50];
    float preco;
    int estoque;
};

struct Venda {
    int codigoProduto;
    int quantidade;
    float valorTotal;
};

int main(){

    struct Produto produto[10];
    struct Venda venda[20];

    int totalProdutos = 0, totalVendas = 0;
    int opcao, codigo, quantidade, encontrado;
    float faturamento = 0, maiorFaturamento = 0;
    int maior = 0;

    do{
        printf("\n--- LOJA ---");
        printf("\n1 - Cadastrar produto");
        printf("\n2 - Registrar venda");
        printf("\n3 - Listar produtos");
        printf("\n4 - Listar vendas");
        printf("\n5 - Faturamento total");
        printf("\n0 - Sair");
        printf("\nOpcao: ");
        scanf("%d", &opcao);

        switch(opcao){

            case 1:
                if(totalProdutos < 10){
                    printf("Codigo: ");
                    scanf("%d", &produto[totalProdutos].codigo);

                    printf("Nome: ");
                    scanf(" %[^\n]", produto[totalProdutos].nome);

                    printf("Preco: ");
                    scanf("%f", &produto[totalProdutos].preco);

                    printf("Estoque: ");
                    scanf("%d", &produto[totalProdutos].estoque);

                    totalProdutos++;

                    printf("Produto cadastrado!\n");
                }else{
                    printf("Limite de produtos atingido!\n");
                }
                break;

            case 2:
                if(totalVendas < 20){
                    printf("Codigo do produto: ");
                    scanf("%d", &codigo);

                    encontrado = 0;

                    for(int i = 0; i < totalProdutos; i++){
                        if(produto[i].codigo == codigo){
                            encontrado = 1;

                            printf("Quantidade vendida: ");
                            scanf("%d", &quantidade);

                            if(quantidade <= produto[i].estoque){
                                venda[totalVendas].codigoProduto = codigo;
                                venda[totalVendas].quantidade = quantidade;

                                venda[totalVendas].valorTotal =
                                produto[i].preco * quantidade;

                                produto[i].estoque =
                                produto[i].estoque - quantidade;

                                totalVendas++;

                                printf("Venda realizada!\n");
                            }else{
                                printf("Estoque insuficiente!\n");
                            }
                        }
                    }

                    if(encontrado == 0){
                        printf("Produto nao encontrado!\n");
                    }
                } else {
                    printf("Limite de vendas atingido!\n");
                }
                break;

            case 3:
                for(int i = 0; i < totalProdutos; i++){
                    printf("\nCodigo: %d", produto[i].codigo);
                    printf("\nNome: %s", produto[i].nome);
                    printf("\nPreco: %.2f", produto[i].preco);
                    printf("\nEstoque: %d", produto[i].estoque);
                }
                break;

            case 4:
                for (int i = 0; i < totalVendas; i++) {
                    printf("\nCodigo do produto: %d\n",
                    venda[i].codigoProduto);

                    printf("\nQuantidade: %d",
                    venda[i].quantidade);

                    printf("\nValor da venda: %.2f",
                    venda[i].valorTotal);
                }
                break;

            case 5:
                faturamento = 0;
                maiorFaturamento = 0;

                for(int i = 0; i < totalVendas; i++){
                    faturamento = faturamento + venda[i].valorTotal;
                }

                for(int i = 0; i < totalProdutos; i++){
                    float totalProduto = 0;

                    for(int j = 0; j < totalVendas; j++){
                        if(venda[j].codigoProduto == produto[i].codigo){
                            totalProduto = totalProduto + venda[j].valorTotal;
                        }
                    }

                    if(totalProduto > maiorFaturamento){
                        maiorFaturamento = totalProduto;
                        maior = i;
                    }
                }

                printf("\nFaturamento total: %.2f\n", faturamento);

                if(totalProdutos > 0){
                    printf("Produto com maior faturamento: %s\n",
                    produto[maior].nome);

                    printf("Faturamento do produto: %.2f\n",
                    maiorFaturamento);
                }
                break;

            case 0:
                printf("\nEncerrando...");
                break;

            default:
                printf("\nOpcao invalida!");
        }

    } while (opcao != 0);

    return 0;
}
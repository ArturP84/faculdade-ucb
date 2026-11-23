#include <stdio.h>

struct Produto{
    int codigo;
    char nome[50];
    float preco;
    int quantidade;
};

void reporEstoque(struct Produto *p, int quantidade){
    p->quantidade = p->quantidade + quantidade;
}

void registrarVenda(struct Produto *p, int quantidade){
    if(quantidade <= p->quantidade){
        p->quantidade = p->quantidade - quantidade;
        printf("\nVenda realizada!");
    }else{
        printf("\nEstoque insuficiente!");
    }
}

int main(){

    struct Produto produto[15];
    int total = 0;
    int opcao, codigo, quantidade, encontrado;
    float valorTotal, maiorValor;

    do{
        printf("\n--- PAPELARIA ---");
        printf("\n1 - Cadastrar produto");
        printf("\n2 - Listar produtos");
        printf("\n3 - Repor estoque");
        printf("\n4 - Registrar venda");
        printf("\n5 - Consultar produto");
        printf("\n0 - Sair");
        printf("\nEscolha: ");
        scanf("%d", &opcao);

        switch(opcao){

            case 1:
                if(total < 15){
                    printf("Codigo: ");
                    scanf("%d", &codigo);

                    encontrado = 0;

                    for(int i = 0; i < total; i++){
                        if(produto[i].codigo == codigo){
                            encontrado = 1;
                        }
                    }

                    if (encontrado == 0){
                        produto[total].codigo = codigo;

                        printf("Nome: ");
                        scanf(" %[^\n]", produto[total].nome);

                        printf("Preco: ");
                        scanf("%f", &produto[total].preco);

                        printf("Quantidade: ");
                        scanf("%d", &produto[total].quantidade);

                        total++;

                        printf("Produto cadastrado!\n");
                    }else{
                        printf("Codigo ja existe!\n");
                    }
                }else{
                    printf("Limite de produtos atingido!\n");
                }
                break;

            case 2:
                valorTotal = 0;
                maiorValor = 0;

                for(int i = 0; i < total; i++){
                    printf("\nCodigo: %d", produto[i].codigo);
                    printf("\nNome: %s", produto[i].nome);
                    printf("\nPreco: %.2f", produto[i].preco);
                    printf("\nEstoque: %d", produto[i].quantidade);
                    printf("\nValor em estoque: %.2f\n",
                    produto[i].preco * produto[i].quantidade);

                    valorTotal = valorTotal +
                    (produto[i].preco * produto[i].quantidade);

                    if(produto[i].preco * produto[i].quantidade > maiorValor){
                        maiorValor = produto[i].preco * produto[i].quantidade;
                        encontrado = i;
                    }
                }

                printf("\nValor total do estoque: %.2f", valorTotal);

                if(total > 0){
                    printf("\nProduto com maior valor em estoque: %s",
                    produto[encontrado].nome);
                }
                break;

            case 3:
                printf("Codigo do produto: ");
                scanf("%d", &codigo);

                encontrado = 0;

                for(int i = 0; i < total; i++){
                    if(produto[i].codigo == codigo){
                        encontrado = 1;

                        printf("Quantidade para repor: ");
                        scanf("%d", &quantidade);

                        reporEstoque(&produto[i], quantidade);

                        printf("Estoque atualizado!\n");
                    }
                }

                if(encontrado == 0){
                    printf("Produto nao encontrado!\n");
                }
                break;

            case 4:
                printf("Codigo do produto: ");
                scanf("%d", &codigo);

                encontrado = 0;

                for(int i = 0; i < total; i++){
                    if(produto[i].codigo == codigo){
                        encontrado = 1;

                        printf("Quantidade da venda: ");
                        scanf("%d", &quantidade);

                        registrarVenda(&produto[i], quantidade);
                    }
                }

                if(encontrado == 0){
                    printf("Produto nao encontrado!\n");
                }
                break;

            case 5:
                printf("Codigo do produto: ");
                scanf("%d", &codigo);

                encontrado = 0;

                for(int i = 0; i < total; i++){
                    if (produto[i].codigo == codigo) {
                        encontrado = 1;

                        printf("\nNome: %s", produto[i].nome);
                        printf("\nPreco: %.2f", produto[i].preco);
                        printf("\nQuantidade: %d", produto[i].quantidade);
                        printf("\nValor total: %.2f",
                        produto[i].preco * produto[i].quantidade);
                    }
                }

                if(encontrado == 0){
                    printf("Produto nao encontrado!\n");
                }
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}
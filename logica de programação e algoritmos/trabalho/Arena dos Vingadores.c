#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 4

// Guarda as informacoes dos herois.
typedef struct {
    char nome[30];
    char poder[40];
    int vida;
} Heroi;

// Limpa a tela do Windows.
void limparTela() {
    system("cls");
}

// Aguarda o jogador pressionar uma tecla.
void esperar() {
    system("pause > nul");
}

// Le uma opcao e verifica se ela e valida.
int lerOpcao(int min, int max) {
    int n, r, c;

    while (1) {
        r = scanf("%d", &n);

        if (r == EOF)
            exit(0);

        while ((c = getchar()) != '\n' && c != EOF) {}

        if (r == 1 && n >= min && n <= max)
            return n;

        printf("Opcao invalida. Tente novamente: ");
    }
}

// Mostra os quatro herois armazenados no vetor.
void mostrarHerois(Heroi herois[]) {
    int i;

    limparTela();
    printf("===== HEROIS =====\n");

    for (i = 0; i < N; i++)
        printf("%d - %s | %s\n",
               i + 1, herois[i].nome, herois[i].poder);
}

// Apresenta as regras e os ataques.
void mostrarRegras() {
    limparTela();

    printf("===== REGRAS =====\n");
    printf("Todos comecam com 100 de vida.\n");
    printf("1 - Basico: 15 de dano e 90%% de chance.\n");
    printf("2 - Medio: 25 de dano e 70%% de chance.\n");
    printf("3 - Especial: 40 de dano e 50%% de chance.\n");
    printf("Apos vencer, recupera 30%% da vida restante.\n");
    printf("Venca tres batalhas para ser campeao!\n");
}

// Calcula se o ataque acertou e retorna o dano.
int calcularDano(int ataque) {
    int dano, chance;

    switch (ataque) {
        case 1: dano = 15; chance = 90; break;
        case 2: dano = 25; chance = 70; break;
        case 3: dano = 40; chance = 50; break;
        default: return 0;
    }

    if (rand() % 100 < chance)
        return dano;

    return 0;
}

// Diminui a vida original utilizando um ponteiro.
void aplicarDano(int *vida, int dano) {
    *vida -= dano;

    if (*vida < 0)
        *vida = 0;
}

// Executa uma batalha e registra os resultados na matriz.
int combater(Heroi *jogador, Heroi *inimigo,
             int historico[3][4], int rodada, int indice) {

    int ataque, dano, ataqueInimigo;
    int causado = 0, recebido = 0;

    char *nomes[] = {"", "Basico", "Medio", "Especial"};

    while (jogador->vida > 0 && inimigo->vida > 0) {

        limparTela();

        printf("===== %s VS %s =====\n",
               jogador->nome, inimigo->nome);

        printf("\nSua vida: %d HP\n", jogador->vida);
        printf("Vida do inimigo: %d HP\n", inimigo->vida);

        printf("\n1 - Ataque basico (15 dano)\n");
        printf("2 - Ataque medio (25 dano)\n");
        printf("3 - Ataque especial (40 dano)\n");
        printf("\nEscolha seu ataque: ");

        ataque = lerOpcao(1, 3);
        dano = calcularDano(ataque);

        aplicarDano(&inimigo->vida, dano);
        causado += dano;

        printf("\n===== RESULTADO DA RODADA =====\n");

        if (dano > 0)
            printf("Voce acertou! Ataque %s: %d de dano.\n",
                   nomes[ataque], dano);
        else
            printf("Voce errou o ataque!\n");

        if (inimigo->vida > 0) {

            ataqueInimigo = rand() % 3 + 1;
            dano = calcularDano(ataqueInimigo);

            aplicarDano(&jogador->vida, dano);
            recebido += dano;

            if (dano > 0)
                printf("Inimigo acertou! Ataque %s: %d de dano.\n",
                       nomes[ataqueInimigo], dano);
            else
                printf("O inimigo errou o ataque!\n");

        } else {
            printf("O inimigo foi derrotado!\n");
        }

        printf("\nPressione uma tecla para continuar...");
        esperar();
    }

    limparTela();

    // Guarda os resultados da batalha na matriz.
    historico[rodada][0] = indice;
    historico[rodada][1] = causado;
    historico[rodada][2] = recebido;
    historico[rodada][3] = jogador->vida > 0;

    if (jogador->vida > 0)
        printf("VOCE VENCEU A BATALHA!\n");
    else
        printf("VOCE PERDEU A BATALHA!\n");

    esperar();

    return jogador->vida > 0;
}

// Recupera 30% da vida atual, sem ultrapassar 100.
void recuperarVida(Heroi *jogador) {
    jogador->vida += jogador->vida * 30 / 100;

    if (jogador->vida > 100)
        jogador->vida = 100;

    printf("\nVoce recuperou vida! Total: %d HP\n",
           jogador->vida);

    esperar();
}

// Permite escolher um heroi e um adversario.
void iniciarLuta(Heroi herois[]) {
    int jogador, inimigo;
    int historico[3][4] = {{0}};

    mostrarHerois(herois);

    printf("\nEscolha seu heroi: ");
    jogador = lerOpcao(1, N) - 1;

    printf("Escolha o adversario: ");
    inimigo = lerOpcao(1, N) - 1;

    if (jogador == inimigo) {
        printf("Voce nao pode lutar contra si mesmo!\n");
        esperar();
        return;
    }

    herois[jogador].vida = 100;
    herois[inimigo].vida = 100;

    combater(&herois[jogador], &herois[inimigo],
             historico, 0, inimigo);
}

// Organiza as tres batalhas e mostra o resultado do campeonato.
void iniciarCampeonato(Heroi herois[]) {
    int historico[3][4] = {{0}};
    int jogador, i, partidas = 0;

    mostrarHerois(herois);

    printf("\nEscolha seu heroi: ");
    jogador = lerOpcao(1, N) - 1;

    for (i = 0; i < N; i++)
        herois[i].vida = 100;

    // Enfrenta os outros tres herois na ordem do vetor.
    for (i = 0; i < N; i++) {

        if (i == jogador)
            continue;

        if (!combater(&herois[jogador], &herois[i],
                      historico, partidas, i))
            break;

        partidas++;

        if (partidas < 3)
            recuperarVida(&herois[jogador]);
    }

    limparTela();

    printf("===== HISTORICO DO CAMPEONATO =====\n");

    // Mostra os resultados registrados na matriz.
    for (i = 0; i < partidas + (partidas < 3); i++) {

        printf("\nAdversario: %s\n",
               herois[historico[i][0]].nome);

        printf("Dano causado: %d\n", historico[i][1]);
        printf("Dano recebido: %d\n", historico[i][2]);

        printf("Resultado: %s\n",
               historico[i][3] ? "Vitoria" : "Derrota");
    }

    if (partidas == 3)
        printf("\nPARABENS! VOCE E O CAMPEAO!\n");
    else
        printf("\nFim do campeonato!\n");

    esperar();
}

int main() {

    // Vetor com os quatro herois.
    Heroi herois[N] = {
        {"Hulk", "Superforca", 100},
        {"Thor", "Poder do trovao", 100},
        {"Homem de Ferro", "Armadura tecnologica", 100},
        {"Capitao America", "Super soldado", 100}
    };

    int opcao;

    srand(time(NULL));

    // Mantem o menu funcionando ate o jogador sair.
    do {
        limparTela();

        printf("===== ARENA DOS VINGADORES =====\n");
        printf("1 - Conhecer os herois\n");
        printf("2 - Conhecer as regras\n");
        printf("3 - Iniciar uma luta\n");
        printf("4 - Iniciar campeonato\n");
        printf("0 - Sair\n");

        printf("\nEscolha: ");
        opcao = lerOpcao(0, 4);

        switch (opcao) {
            case 1:
                mostrarHerois(herois);
                printf("\nPressione qualquer tecla para continuar...");
                esperar();
                break;

            case 2:
                mostrarRegras();
                printf("\nPressione qualquer tecla para continuar...");
                esperar();
                break;

            case 3:
                iniciarLuta(herois);
                break;

            case 4:
                iniciarCampeonato(herois);
                break;

            case 0:
                printf("Jogo encerrado!\n");
                break;
        }

    } while (opcao != 0);

    return 0;
}

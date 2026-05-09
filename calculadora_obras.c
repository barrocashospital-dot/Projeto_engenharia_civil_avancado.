#include <stdio.h>
#include <stdlib.h>

// Funcao usada quando o resultado precisa ser um numero inteiro para cima.
// Exemplo: se o calculo der 10.2 caixas, na pratica precisa comprar 11 caixas.
int arredondarParaCima(float valor) {
    int inteiro = (int) valor;

    if (valor > inteiro) {
        return inteiro + 1;
    }

    return inteiro;
}

// Funcao para ler medidas e precos que nao podem ser zero ou negativos.
// Ela repete a pergunta enquanto o usuario nao digitar um valor valido.
float lerFloatPositivo(const char *mensagem) {
    float valor;

    do {
        printf("%s", mensagem);
        scanf("%f", &valor);

        if (valor <= 0) {
            printf("Valor invalido! Digite um numero maior que zero.\n");
        }
    } while (valor <= 0);

    return valor;
}

int main() {
    // Variaveis que guardam as opcoes escolhidas em cada menu.
    int opcaoprincipal;
    int opcaoConcreto;
    int opcaoAlvenaria;
    int opcaoRevestimento;
    int opcaoPintura;
    int opcaosapata;

    // Variaveis usadas no calculo do concreto estrutural.
    // O volume sempre segue a ideia: comprimento x largura x altura/espessura.
    float comprimentoViga = 0, larguraViga = 0, alturaViga = 0, volumeViga = 0;
    float comprimentoLaje = 0, larguraLaje = 0, espessuraLaje = 0, volumeLaje = 0;
    float larguraPilar = 0, profundidadePilar = 0, alturaPilar = 0, volumePilar = 0;
    float volumeTotalConcreto = 0, custoTotalConcreto = 0;

    // Estimativa simples de materiais para o concreto.
    float sacosCimento = 0, areia = 0, brita = 0, agua = 0;

    // Variaveis da alvenaria.
    // Aqui o programa calcula area da parede, quantidade de tijolos e custo.
    float comprimentoParede = 0, alturaParede = 0;
    float areaParede = 0, quantidadeTijolos = 0;
    float quantidadeTijolosComPerda = 0, custoAlvenaria = 0;
    float precoTijolo = 0;

    // Variaveis do revestimento.
    // O programa calcula quantas pecas e caixas serao necessarias.
    float comprimentoPiso = 0, larguraPiso = 0;
    float areaPiso = 0, quantidadePecas = 0;
    float quantidadePecasComPerda = 0, quantidadeCaixas = 0, custoRevestimento = 0;
    float comprimentoPeca = 0, larguraPeca = 0, pecasPorCaixa = 0, precoCaixa = 0;

    // Variaveis da pintura.
    // A area liquida desconta portas e janelas da area total das paredes.
    float areaTotalParedes = 0, areaPortas = 0, areaJanelas = 0;
    float areaLiquidaPintura = 0, litrosTinta = 0, custoPintura = 0;
    float rendimentoTinta = 0, precoLitroTinta = 0;

    // Variaveis da fundacao, usando a sapata como exemplo.
    float comprimentosapata = 0, largurasapata = 0, alturasapata = 0;
    float volumesapata = 0, custofundacao = 0;

    // Preco padrao do concreto por metro cubico.
    // O usuario ainda pode alterar esse valor dentro dos calculos de custo.
    float precoconcreto = 50;
    float novoPrecoConcreto = 0;

    // O laco principal mantem o programa rodando ate o usuario escolher sair.
    do {
        printf("\n========================================\n");
        printf("          CALCULADORA DE OBRAS          \n");
        printf("========================================\n");
        printf("1 - Fundacao\n");
        printf("2 - Concreto estrutural\n");
        printf("3 - Alvenaria\n");
        printf("4 - Revestimento\n");
        printf("5 - Pintura\n");
        printf("0 - Sair do programa\n");
        printf("Escolha a opcao: ");
        scanf("%d", &opcaoprincipal);

        switch(opcaoprincipal) {
            case 1:
                // Menu da fundacao: calcula volume e custo da sapata.
                do {
                    printf("\n--- MENU FUNDACAO ---\n");
                    printf("1 - Calcular volume da sapata\n");
                    printf("2 - Calcular custo da fundacao\n");
                    printf("3 - Voltar ao menu principal\n");
                    printf("Escolha a opcao: ");
                    scanf("%d", &opcaosapata);

                    switch (opcaosapata) {
                        case 1:
                            // Volume da sapata = comprimento x largura x altura.
                            comprimentosapata = lerFloatPositivo("Qual foi o comprimento da sapata? ");
                            alturasapata = lerFloatPositivo("Qual foi a altura da sapata? ");
                            largurasapata = lerFloatPositivo("Qual foi a largura da sapata? ");

                            volumesapata = comprimentosapata * largurasapata * alturasapata;
                            printf("-> O volume total da sapata sera: %.2f m3\n", volumesapata);
                            break;

                        case 2:
                            // Se o volume ainda nao foi calculado, o usuario pode informar manualmente.
                            if (volumesapata <= 0) {
                                volumesapata = lerFloatPositivo("Informe o volume da sapata em m3: ");
                            } else {
                                printf("Volume atual da sapata: %.2f m3\n", volumesapata);
                            }

                            printf("Preco atual do concreto: R$ %.2f por m3\n", precoconcreto);
                            printf("Digite um novo preco por m3 ou 0 para manter o atual: ");
                            scanf("%f", &novoPrecoConcreto);

                            if (novoPrecoConcreto > 0) {
                                precoconcreto = novoPrecoConcreto;
                            }

                            // Custo da fundacao = volume da sapata x preco do concreto.
                            custofundacao = volumesapata * precoconcreto;
                            printf("-> O preco da fundacao sera: R$ %.2f\n", custofundacao);
                            break;

                        case 3:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida! Tente novamente.\n");
                            break;
                    }
                } while (opcaosapata != 3);
                break;

            case 2:
                // Menu do concreto estrutural: laje, viga, pilar e estimativa de materiais.
                do {
                    printf("\n--- CONCRETO ESTRUTURAL ---\n");
                    printf("1 - Volume de laje\n");
                    printf("2 - Volume de viga\n");
                    printf("3 - Volume de pilar\n");
                    printf("4 - Estimar materiais e custos totais do concreto\n");
                    printf("5 - Voltar\n");
                    printf("Escolha a opcao: ");
                    scanf("%d", &opcaoConcreto);

                    switch (opcaoConcreto) {
                        case 1:
                            printf("\n-- Calculo do Volume da Laje --\n");
                            // Volume da laje = comprimento x largura x espessura.
                            comprimentoLaje = lerFloatPositivo("Qual o comprimento da laje? ");
                            larguraLaje = lerFloatPositivo("Qual a largura da laje? ");
                            espessuraLaje = lerFloatPositivo("Qual a espessura da laje? ");

                            volumeLaje = comprimentoLaje * larguraLaje * espessuraLaje;
                            printf("-> O volume da laje sera: %.2f m3\n", volumeLaje);
                            break;

                        case 2:
                            printf("\n-- Calculo do Volume da Viga --\n");
                            // Volume da viga = comprimento x largura x altura.
                            comprimentoViga = lerFloatPositivo("Qual o comprimento da viga? ");
                            larguraViga = lerFloatPositivo("Qual a largura da viga? ");
                            alturaViga = lerFloatPositivo("Qual a altura da viga? ");

                            volumeViga = comprimentoViga * larguraViga * alturaViga;
                            printf("-> O volume da viga sera: %.2f m3\n", volumeViga);
                            break;

                        case 3:
                            printf("\n-- Calculo do Volume do Pilar --\n");
                            // Volume do pilar = largura x profundidade x altura.
                            larguraPilar = lerFloatPositivo("Qual a largura do pilar? ");
                            profundidadePilar = lerFloatPositivo("Qual a profundidade do pilar? ");
                            alturaPilar = lerFloatPositivo("Qual a altura do pilar? ");

                            volumePilar = larguraPilar * profundidadePilar * alturaPilar;
                            printf("-> O volume do pilar sera: %.2f m3\n", volumePilar);
                            break;

                        case 4:
                            printf("\n-- Estimativa de Custos e Materiais --\n");
                            // Soma os volumes ja calculados de laje, viga e pilar.
                            volumeTotalConcreto = volumeLaje + volumeViga + volumePilar;

                            if (volumeTotalConcreto <= 0) {
                                printf("Nenhum volume de laje, viga ou pilar foi calculado ainda.\n");
                                break;
                            }

                            printf("Preco atual do concreto: R$ %.2f por m3\n", precoconcreto);
                            printf("Digite um novo preco por m3 ou 0 para manter o atual: ");
                            scanf("%f", &novoPrecoConcreto);

                            if (novoPrecoConcreto > 0) {
                                precoconcreto = novoPrecoConcreto;
                            }

                            custoTotalConcreto = volumeTotalConcreto * precoconcreto;

                            // Estimativa aproximada por metro cubico de concreto.
                            // Esses valores podem variar conforme o traco usado na obra.
                            sacosCimento = volumeTotalConcreto * 7;
                            areia = volumeTotalConcreto * 0.50f;
                            brita = volumeTotalConcreto * 0.80f;
                            agua = volumeTotalConcreto * 180;

                            printf("Volume total de concreto estrutural: %.2f m3\n", volumeTotalConcreto);
                            printf("Sacos de cimento estimados: %.1f sacos\n", sacosCimento);
                            printf("Areia estimada: %.2f m3\n", areia);
                            printf("Brita estimada: %.2f m3\n", brita);
                            printf("Agua estimada: %.1f litros\n", agua);
                            printf("Custo total do concreto estrutural: R$ %.2f\n", custoTotalConcreto);
                            break;

                        case 5:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida! Tente novamente.\n");
                            break;
                    }
                } while (opcaoConcreto != 5);
                break;

            case 3:
                // Menu da alvenaria: calcula quantidade de tijolos e custo.
                do {
                    printf("\n--- ALVENARIA ---\n");
                    printf("1 - Calcular quantidade de tijolos\n");
                    printf("2 - Calcular custo da alvenaria\n");
                    printf("3 - Voltar\n");
                    printf("Escolha a opcao: ");
                    scanf("%d", &opcaoAlvenaria);

                    switch (opcaoAlvenaria) {
                        case 1:
                            comprimentoParede = lerFloatPositivo("Qual o comprimento total das paredes? ");
                            alturaParede = lerFloatPositivo("Qual a altura das paredes? ");

                            // Area da parede = comprimento total x altura.
                            areaParede = comprimentoParede * alturaParede;

                            // Foi usado 25 tijolos por metro quadrado como estimativa.
                            quantidadeTijolos = areaParede * 25;

                            // Acrescenta 10% para perdas, quebras e recortes.
                            quantidadeTijolosComPerda = quantidadeTijolos * 1.10f;

                            printf("Area total de parede: %.2f m2\n", areaParede);
                            printf("Quantidade de tijolos sem perda: %.0f unidades\n", quantidadeTijolos);
                            printf("Quantidade de tijolos com 10%% de perda: %d unidades\n", arredondarParaCima(quantidadeTijolosComPerda));
                            break;

                        case 2:
                            if (quantidadeTijolosComPerda <= 0) {
                                quantidadeTijolosComPerda = lerFloatPositivo("Informe a quantidade de tijolos com perda: ");
                            }

                            precoTijolo = lerFloatPositivo("Qual o preco de cada tijolo? R$ ");

                            // O custo usa a quantidade arredondada para cima.
                            custoAlvenaria = arredondarParaCima(quantidadeTijolosComPerda) * precoTijolo;

                            printf("-> O custo da alvenaria sera: R$ %.2f\n", custoAlvenaria);
                            break;

                        case 3:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida! Tente novamente.\n");
                            break;
                    }
                } while (opcaoAlvenaria != 3);
                break;

            case 4:
                // Menu do revestimento: calcula quantidade de pecas, caixas e custo.
                do {
                    printf("\n--- REVESTIMENTO ---\n");
                    printf("1 - Calcular quantidade de pecas/caixas\n");
                    printf("2 - Calcular custo do revestimento\n");
                    printf("3 - Voltar\n");
                    printf("Escolha a opcao: ");
                    scanf("%d", &opcaoRevestimento);

                    switch (opcaoRevestimento) {
                        case 1:
                            comprimentoPiso = lerFloatPositivo("Qual o comprimento da area do piso/parede? ");
                            larguraPiso = lerFloatPositivo("Qual a largura da area do piso/parede? ");
                            comprimentoPeca = lerFloatPositivo("Qual o comprimento de cada peca? ");
                            larguraPeca = lerFloatPositivo("Qual a largura de cada peca? ");
                            pecasPorCaixa = lerFloatPositivo("Quantas pecas vem em cada caixa? ");

                            // Area que recebera revestimento.
                            areaPiso = comprimentoPiso * larguraPiso;

                            // Quantidade de pecas = area total / area de cada peca.
                            quantidadePecas = areaPiso / (comprimentoPeca * larguraPeca);

                            // Acrescenta 10% para perdas e recortes.
                            quantidadePecasComPerda = quantidadePecas * 1.10f;

                            // Divide pelas pecas por caixa e arredonda para cima.
                            quantidadeCaixas = arredondarParaCima(quantidadePecasComPerda / pecasPorCaixa);

                            printf("Area total de revestimento: %.2f m2\n", areaPiso);
                            printf("Quantidade de pecas sem perda: %d unidades\n", arredondarParaCima(quantidadePecas));
                            printf("Quantidade de pecas com 10%% de perda: %d unidades\n", arredondarParaCima(quantidadePecasComPerda));
                            printf("Quantidade de caixas: %.0f caixas\n", quantidadeCaixas);
                            break;

                        case 2:
                            if (quantidadeCaixas <= 0) {
                                quantidadeCaixas = lerFloatPositivo("Informe a quantidade de caixas: ");
                            }

                            precoCaixa = lerFloatPositivo("Qual o preco de cada caixa? R$ ");
                            custoRevestimento = quantidadeCaixas * precoCaixa;

                            printf("-> O custo do revestimento sera: R$ %.2f\n", custoRevestimento);
                            break;

                        case 3:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida! Tente novamente.\n");
                            break;
                    }
                } while (opcaoRevestimento != 3);
                break;

            case 5:
                // Menu da pintura: calcula litros de tinta e custo.
                do {
                    printf("\n--- PINTURA ---\n");
                    printf("1 - Calcular litros de tinta\n");
                    printf("2 - Calcular custo da pintura\n");
                    printf("3 - Voltar\n");
                    printf("Escolha a opcao: ");
                    scanf("%d", &opcaoPintura);

                    switch (opcaoPintura) {
                        case 1:
                            areaTotalParedes = lerFloatPositivo("Informe a area total das paredes em m2: ");
                            printf("Informe a area total das portas em m2: ");
                            scanf("%f", &areaPortas);
                            printf("Informe a area total das janelas em m2: ");
                            scanf("%f", &areaJanelas);
                            rendimentoTinta = lerFloatPositivo("Informe o rendimento da tinta em m2 por litro: ");

                            // Se o usuario digitar area negativa para portas ou janelas,
                            // o programa considera zero para nao atrapalhar o calculo.
                            if (areaPortas < 0) {
                                areaPortas = 0;
                            }

                            if (areaJanelas < 0) {
                                areaJanelas = 0;
                            }

                            // Area liquida = area total - portas - janelas.
                            areaLiquidaPintura = areaTotalParedes - areaPortas - areaJanelas;

                            // Evita area negativa caso as aberturas sejam maiores que a area total.
                            if (areaLiquidaPintura < 0) {
                                areaLiquidaPintura = 0;
                            }

                            // Litros necessarios = area a pintar / rendimento da tinta.
                            litrosTinta = areaLiquidaPintura / rendimentoTinta;

                            printf("Area liquida de pintura: %.2f m2\n", areaLiquidaPintura);
                            printf("Litros de tinta necessarios: %.2f litros\n", litrosTinta);
                            break;

                        case 2:
                            if (litrosTinta <= 0) {
                                litrosTinta = lerFloatPositivo("Informe a quantidade de litros de tinta: ");
                            }

                            precoLitroTinta = lerFloatPositivo("Qual o preco por litro da tinta? R$ ");
                            custoPintura = litrosTinta * precoLitroTinta;

                            printf("-> O custo da pintura sera: R$ %.2f\n", custoPintura);
                            break;

                        case 3:
                            printf("Voltando ao menu principal...\n");
                            break;

                        default:
                            printf("Opcao invalida! Tente novamente.\n");
                            break;
                    }
                } while (opcaoPintura != 3);
                break;

            case 0:
                // Encerra o programa quando o usuario escolhe zero.
                printf("\nSaindo do programa... Ate logo!\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
                break;
        }

    } while (opcaoprincipal != 0);

    return 0;
}

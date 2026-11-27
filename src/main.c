/*
 * APInverso - Monitoramento de Riscos Ambientais e Conformidade de EPIs (SESMT)
 * Versao 3.0 (Final): Blindagem de buffer (limpar_buffer) e validacao estrita de scanf
 */

#include <stdio.h>

void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    int setor;
    float ruido, temp;
    int trab, epi;
    float perc_epi;
    float soma_epi = 0;
    int total_rodadas = 0;
    int criticos = 0;
    int resp = 1;

    printf("=== RONDA DE SEGURANCA ===\n");
    printf("1 - Soldagem\n");
    printf("2 - Corte Termico\n");
    printf("3 - Pintura Industrial\n");
    printf("4 - Fundicao\n\n");

    while (resp == 1) {
        printf("Digite o codigo do setor (1 a 4): ");
        if (scanf("%d", &setor) != 1 || setor < 1 || setor > 4) {
            limpar_buffer();
            printf("Setor invalido! Tente de novo.\n\n");
            continue;
        }

        printf("Ruido (dB): ");
        if (scanf("%f", &ruido) != 1 || ruido < 0) {
            limpar_buffer();
            printf("Ruido invalido! Digite apenas numeros.\n\n");
            continue;
        }

        printf("Temperatura (C): ");
        if (scanf("%f", &temp) != 1 || temp < 0) {
            limpar_buffer();
            printf("Temperatura invalida! Nao pode ser negativa.\n\n");
            continue;
        }

        printf("Total de trabalhadores no setor: ");
        if (scanf("%d", &trab) != 1 || trab < 0) {
            limpar_buffer();
            printf("Quantidade de trabalhadores invalida!\n\n");
            continue;
        }

        printf("Trabalhadores com EPI completo: ");
        if (scanf("%d", &epi) != 1 || epi > trab || epi < 0) {
            limpar_buffer();
            printf("Quantidade de trabalhadores invalida!\n\n");
            continue;
        }

        if (trab > 0) {
            perc_epi = (epi * 100.0) / trab;
        } else {
            perc_epi = 100.0;
        }

        printf("\n--- RESULTADO ---\n");
        printf("Adesao ao EPI: %.1f%%\n", perc_epi);

        // Ruido
        if (ruido > 100) {
            printf("Ruido: RISCO GRAVE (> 100 dB)\n");
        } else if (ruido > 85) {
            printf("Ruido: ALERTA (> 85 dB) - Usar protetor auricular\n");
        } else {
            printf("Ruido: Normal\n");
        }

        // Temperatura
        if (temp > 40) {
            printf("Temperatura: RISCO GRAVE (> 40 C)\n");
        } else if (temp > 32) {
            printf("Temperatura: ATENCAO (> 32 C) - Fazer pausa termica\n");
        } else {
            printf("Temperatura: Normal\n");
        }

        // Status e recomendacao
        if (ruido > 100 || temp > 40) {
            printf("STATUS: INTERDITADO - INTERDICAO IMEDIATA!\n");
            printf("Recomendacao: Paralisar o setor imediatamente!\n");
            criticos++;
        } else if (perc_epi < 80) {
            printf("STATUS: Nao Conformidade Grave\n");
            printf("Recomendacao: Exigir EPI completo antes de continuar.\n");
            criticos++;
        } else if (ruido > 85 || temp > 32) {
            printf("STATUS: ALERTA\n");
            if (ruido > 85) {
                printf("Recomendacao: Reforcar protecao auditiva.\n");
            }
            if (temp > 32) {
                printf("Recomendacao: Aplicar pausas e hidratacao.\n");
            }
        } else {
            printf("STATUS: LIBERADO\n");
            printf("Recomendacao: Tudo certo, manter atencao.\n");
        }

        soma_epi = soma_epi + perc_epi;
        total_rodadas++;

        printf("\nRegistrar outro setor? (1 = Sim, 0 = Nao): ");
        while (scanf("%d", &resp) != 1 || (resp != 0 && resp != 1)) {
            limpar_buffer();
            printf("Opcao invalida! Digite 1 (Sim) ou 0 (Nao): ");
        }
        printf("\n");
    }

    printf("=== RESUMO DO DIA ===\n");
    if (total_rodadas > 0) {
        printf("Media de adesao aos EPIs: %.1f%%\n", soma_epi / total_rodadas);
        printf("Setores em situacao critica: %d\n", criticos);
    } else {
        printf("Nenhuma inspecao registrada.\n");
    }

    return 0;
}

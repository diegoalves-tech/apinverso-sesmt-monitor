# APInverso - Monitoramento de Riscos Ambientais e EPIs (SESMT)

Aplicação em linha de comando desenvolvida em C para apoiar as rondas técnicas do SESMT em áreas de siderurgia e caldeiraria pesada (Demanda Industrial 15). O programa automatiza a avaliação de ruído, temperatura e adesão a Equipamentos de Proteção Individual (EPIs) com base nos critérios da NR-06 e NR-15.

Apresentação interativa e simulador online: https://diegoalves-tech.github.io/apinverso-sesmt-monitor/

## Contexto

Nas inspeções de rotina em chão de fábrica, o registro manual em papel atrasava a consolidação dos dados e dificultava a tomada de decisão imediata diante de exposições críticas ao calor, ruído excessivo ou falta de EPI. O sistema foi criado para validar as medições na hora da ronda e indicar rapidamente se o setor pode operar normalmente, precisa de medidas preventivas ou deve ser interditado.

## Setores e Parâmetros de Referência

| Código | Setor | Ruído de Referência | Temperatura de Referência |
| :---: | :--- | :---: | :---: |
| 1 | Soldagem | Até 85 dB | Até 30 °C |
| 2 | Corte Térmico | Até 85 dB | Até 32 °C |
| 3 | Pintura Industrial | Até 80 dB | Até 28 °C |
| 4 | Fundição | Até 85 dB | Até 34 °C |

## Regras de Avaliação

- **RN-01 (Validação de entrada):** verifica se o código do setor está entre 1 e 4, se ruído e temperatura não são negativos e se o número de trabalhadores com EPI não ultrapassa o total do setor.
- **RN-02 (Interdição imediata):** ruído acima de 100 dB ou temperatura acima de 40 °C bloqueiam o setor imediatamente, independentemente do percentual de uso de EPI.
- **RN-03 (Alerta operacional):** ruído acima de 85 dB ou temperatura acima de 32 °C geram alerta com recomendação de reforço na proteção auditiva, pausas térmicas e hidratação.
- **RN-04 (Conformidade de EPI):** calcula a adesão percentual `(epi * 100.0) / total`. Índices abaixo de 80% classificam o setor em Não Conformidade Grave.
- **RN-05 (Resumo da ronda):** libera setores dentro dos limites seguros e exibe ao final a média geral de adesão aos EPIs e a contagem de setores críticos no dia.

## Como Compilar e Executar

É necessário ter o compilador GCC instalado.

```bash
# Clonar o repositório
git clone [https://github.com/diegoalves-tech/apinverso-sesmt-monitor.git](https://github.com/diegoalves-tech/apinverso-sesmt-monitor.git)
cd apinverso-sesmt-monitor

# Compilar a versão final
gcc -Wall -Wextra src/main.c -o apinverso

# Executar no Linux/macOS
./apinverso

# Executar no Windows
apinverso.exe

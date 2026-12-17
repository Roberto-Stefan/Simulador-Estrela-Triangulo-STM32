# Simulador Didático de Partida Estrela-Triângulo com STM32

**Simulação educacional da lógica de comando com LEDs — NUCLEO-G474RE / STM32G474RE**

> **Aviso de segurança:** este repositório documenta uma simulação didática. O firmware aciona LEDs que representam bobinas, contatos auxiliares e ligações do motor. O protótipo mostrado não é um painel de potência e não deve ser ligado diretamente a um motor real, a contatores de potência ou à rede elétrica. O circuito de potência, proteções, intertravamentos físicos e outros componentes necessários para uma instalação real não fazem parte desta montagem. Qualquer adaptação para controle de motor exige projeto elétrico próprio, componentes adequados, validação e supervisão de profissional qualificado.
>
> 
[![Platform STM-32](https://img.shields.io/badge/Platform-STM32-blue?style=for-the-badge&logo=stmicroelectronics&logoColor=white)](https://www.st.com/content/st_com/en.html)
[![Platform Arduino](https://img.shields.io/badge/Platform-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Language C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Platform KiCad](https://img.shields.io/badge/Platform-KiCad-314CB6?style=for-the-badge&logo=kicad&logoColor=white)](https://www.kicad.org/)
[![Demo YouTube](https://img.shields.io/badge/DEMO-YouTube-FF0000?style=for-the-badge&logo=youtube&logoColor=white)](https://youtube.com/shorts/yUFJBEn5TWg?feature=share)

[Português](#português) | [English](#english)

## Português

### Visão geral

Este projeto demonstra, em uma placa **NUCLEO-G474RE**, a lógica de uma partida estrela-triângulo. Botões representam os comandos de partida e emergência; LEDs representam o estado das bobinas, contatos auxiliares e terminais. A sequência é implementada em C com STM32 HAL e uma máquina de estados não bloqueante baseada em `HAL_GetTick()`.

A montagem é parcial e voltada ao ensino. Alguns componentes do circuito elétrico completo não foram incluídos. **A lista específica de componentes ausentes precisa ser confirmada pelo autor antes da publicação final.**

### Demonstração

Vídeo no YouTube: **[https://youtube.com/shorts/yUFJBEn5TWg?feature=share]**

### Foto do Protótipo e Diagrama de Blocos

| Protótipo Didático |
|---|
| ![Protótipo em bancada](images/Prototipo_Bancada.jpg) |



Diagrama de Blocos 



![Diagrama de blocos da partida estrela-triângulo](images/Diagrama_de_Blocos_Estrela_Triangulo.png)



### Como a sequência funciona

1. Em repouso, as saídas são inicializadas e os contatos NF de intertravamento são representados como fechados.
2. Ao pressionar **B1**, o firmware liga K1 (linha) e K3 (estrela), e inicia a contagem.
3. Durante a etapa estrela, o LED do temporizador pisca.
4. Ao fim do tempo de estrela, K3 é desligado.
5. Após um tempo morto, K2 (triângulo) é ligado, desde que o intertravamento indique que K3 está desligado.
6. O sistema permanece em triângulo até que **BB0** (emergência) seja pressionado. A emergência desliga as saídas e reinicializa a sequência.

O firmware está configurado com `TEMPO_ESTRELA = 15000 ms` para tornar as etapas mais fáceis de acompanhar na demonstração em vídeo. O arquivo de referência `docs/Logica_e_pinos_referencia.txt` contém um pseudocódigo com `5000 ms`; esse valor é mantido como referência conceitual, enquanto o firmware usa 15 segundos para a apresentação.

### Mapeamento de GPIO

Os rótulos e pinos abaixo foram extraídos de `Core/Inc/main.h` e da configuração CubeMX (`Simulacao_Estrela_Triangulo.ioc`). Entradas usam `GPIO_PULLUP`: pressionado corresponde a nível baixo. As saídas de indicação usam nível alto para acender o LED.

| Sinal | Direção | GPIO | Função na simulação |
|---|---|---|---|
| BB0 | Entrada | PA11 | Botão de emergência, ativo em nível baixo |
| B1 | Entrada | PB9 | Botão de partida, ativo em nível baixo |
| Led1 | Saída | PA5 | Indicação de sistema liberado |
| BBK1 | Saída | PA6 | Bobina K1 (linha) |
| BBK2 | Saída | PA7 | Bobina K2 (triângulo) |
| CT_13_14_K1 | Saída | PA8 | Contato auxiliar NA de K1 |
| CT_3_4_B1 | Saída | PA9 | Indicação do comando B1 |
| CT_21_22_K2 | Saída | PA10 | Contato NF de intertravamento de K2 |
| TERM_TRIANGULO | Saída | PA12 | Terminais representados para triângulo |
| TERM_ESTRELA | Saída | PC5 | Terminais representados para estrela |
| TERM_K1 | Saída | PC6 | Terminais representados para K1/linha |
| BBKT | Saída | PC7 | Indicação da temporização |
| CT_21_22_K3 | Saída | PC8 | Contato NF de intertravamento de K3 |
| CT_43_44_KT | Saída | PB10 | Contato auxiliar de temporização |
| CT_15_18_KT | Saída | PB4 | Contato temporizado para a etapa estrela |
| CT_25_28_KT | Saída | PB5 | Contato temporizado para a etapa triângulo |
| BBK3 | Saída | PB6 | Bobina K3 (estrela) |

Cada saída representa um sinal de demonstração; os LEDs não são contatos ou bobinas de potência reais.

### Requisitos e abertura do projeto

- Placa **NUCLEO-G474RE**, com MCU STM32G474RE.
- **STM32CubeIDE** e pacote **STM32CubeG4 v1.6.3** (versão indicada no `.ioc`).
- Importar a pasta como projeto STM32CubeIDE ou abrir `Simulacao_Estrela_Triangulo.ioc` no STM32CubeMX/CubeIDE.
- Compilar e gravar somente na montagem didática correspondente, após conferir as ligações físicas e a configuração da placa.

### Estrutura

```text
.
├── Core/                  # aplicação e inicialização do STM32
├── Drivers/               # CMSIS, HAL e BSP Nucleo
├── diagrams/
│   └── Diagrama_de_Blocos_Estrela_Triangulo.drawio
├── docs/
│   └── Logica_e_pinos_referencia.txt
├── images/
│   └── Prototipo_Bancada.jpg
├── Simulacao_Estrela_Triangulo.ioc  # configuração CubeMX
└── README.md
```

### Limitações e itens a confirmar

- O protótipo representa a lógica com LEDs; os componentes ausentes do circuito completo devem ser listados pelo autor.
- O tempo de demonstração de estrela é 15 s no firmware; o pseudocódigo de referência indica 5 s.
- Confirmar licença do projeto antes de publicar.
- Inserir o link do vídeo do YouTube.

### Autor

Roberto L. Stefan — Engenheiro Eletricista

## English

### Overview

This educational prototype demonstrates the control sequence of a star-delta motor starter on an **NUCLEO-G474RE** board. Push buttons represent start and emergency commands, while LEDs represent contactor coils, auxiliary contacts, and motor terminals. The state machine is written in C using the STM32 HAL and non-blocking `HAL_GetTick()` timing.

The hardware is a partial teaching simulation. Some parts of the complete electrical system are not included; the author should confirm the exact missing-component list before publication.

### Demonstration

YouTube video: **[https://youtube.com/shorts/yUFJBEn5TWg?feature=share]**

### Sequence

1. Outputs are initialized to their rest state, including the normally closed interlock indicators.
2. Pressing **B1** energizes the simulated K1 (line) and K3 (star) outputs and starts the timer.
3. The timer LED blinks while the star interval is active.
4. At the end of the star interval, K3 is turned off.
5. After a dead time, K2 (delta) is turned on if the K3 interlock indicates that K3 is off.
6. The simulation remains in delta until **BB0** (emergency) is pressed; the emergency input resets all outputs and returns the sequence to idle.

The firmware uses `TEMPO_ESTRELA = 15000 ms` so the sequence is easier to follow in the demonstration video. The supplied pseudocode reference uses `5000 ms`; that value is retained as a conceptual reference, while the firmware uses 15 seconds for the presentation.

### GPIO mapping

The pin names and assignments below come from `Core/Inc/main.h` and the CubeMX `.ioc` file. Inputs use pull-ups and are active low. Indicator outputs are active high.

| Signal | Direction | GPIO | Simulation role |
|---|---|---|---|
| BB0 | Input | PA11 | Active-low emergency button |
| B1 | Input | PB9 | Active-low start button |
| Led1 | Output | PA5 | System-ready indicator |
| BBK1 | Output | PA6 | K1 line coil indicator |
| BBK2 | Output | PA7 | K2 delta coil indicator |
| CT_13_14_K1 | Output | PA8 | K1 normally-open auxiliary contact |
| CT_3_4_B1 | Output | PA9 | Start command indicator |
| CT_21_22_K2 | Output | PA10 | K2 normally-closed interlock indicator |
| TERM_TRIANGULO | Output | PA12 | Delta terminal indicator |
| TERM_ESTRELA | Output | PC5 | Star terminal indicator |
| TERM_K1 | Output | PC6 | K1/line terminal indicator |
| BBKT | Output | PC7 | Timer indicator |
| CT_21_22_K3 | Output | PC8 | K3 normally-closed interlock indicator |
| CT_43_44_KT | Output | PB10 | Timer auxiliary contact indicator |
| CT_15_18_KT | Output | PB4 | Timed contact for star stage |
| CT_25_28_KT | Output | PB5 | Timed contact for delta stage |
| BBK3 | Output | PB6 | K3 star coil indicator |

These signals drive simulation LEDs and do not constitute real contactor coils or power contacts.

### Requirements

- **NUCLEO-G474RE** board with STM32G474RE MCU.
- **STM32CubeIDE** and **STM32CubeG4 v1.6.3** (as specified by the `.ioc` configuration).
- Import the project into STM32CubeIDE or open `Simulacao_Estrela_Triangulo.ioc` with STM32CubeMX/CubeIDE.

### Safety and scope

This repository is for educational simulation only. The firmware and breadboard prototype must not be connected directly to a real motor, power contactors, or mains electricity. A real motor-control panel requires a separate electrical design, suitable protection and hardware interlocking, validation, and qualified supervision. The complete power circuit and some components are outside this prototype's scope.

### Items to confirm before publication

- Exact list of components absent from the complete circuit.
- Project license.
- YouTube demonstration URL.

### Author

Roberto L. Stefan — Electrical Engineer



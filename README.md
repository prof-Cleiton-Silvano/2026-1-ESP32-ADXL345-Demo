# Projeto Didatico: ESP32-S3 + ADXL345 para Vibracoes

Este repositorio foi preparado para servir como base didatica de aquisicao de dados de aceleracao com o **ESP32-S3 N16R8** na placa **YD-ESP32-23 - 2022-V1.3** com USB-C, usando **Arduino Framework via PlatformIO**.

O objetivo inicial e simples:

- ler o acelerometro **ADXL345** por I2C;
- criar uma rede Wi-Fi local pelo proprio ESP32-S3;
- disponibilizar uma pagina HTTP;
- exibir um grafico em tempo real com os eixos X, Y e Z.

## Estrutura do repositorio

```text
.
|-- docs/
|   |-- ligacao_eletronica.md
|   `-- roteiro_de_aula.md
|-- include/
|-- lib/
|-- src/
|   `-- main.cpp
|-- test/
|-- .gitignore
|-- partitions_16mb.csv
`-- platformio.ini
```

## Requisitos para os alunos

Para replicar nos computadores dos alunos, a sugestao e padronizar:

1. Instalar o **VS Code**.
2. Instalar a extensao **PlatformIO IDE**.
3. Clonar ou copiar este repositorio.
4. Conectar a placa via USB-C.
5. Compilar e gravar o firmware.
6. Abrir o monitor serial.
7. Conectar o celular ou notebook na rede Wi-Fi criada pelo ESP.
8. Abrir `http://192.168.4.1`.

## Configuracao adotada

- Framework: `arduino`
- Ambiente PlatformIO: `yd_esp32_s3_adxl345`
- Placa base usada no PlatformIO: `esp32-s3-devkitc-1`
- Flash/PSRAM configurados para um modulo **N16R8** comum
- I2C:
  - `SDA = GPIO 8`
  - `SCL = GPIO 9`
- Wi-Fi em modo ponto de acesso:
  - SSID: `ADXL345-Lab`
  - senha: `vibracoes123`

## Como compilar e gravar

No VS Code com PlatformIO:

1. Abrir esta pasta.
2. Esperar o PlatformIO carregar o projeto.
3. Clicar em `Build`.
4. Clicar em `Upload`.
5. Abrir `Monitor`.

Se preferir linha de comando e o `pio` estiver instalado:

```bash
pio run
pio run --target upload
pio device monitor -b 115200
```

## Como usar no experimento inicial

1. Ligue o ADXL345 ao ESP32-S3 conforme a documentacao em [docs/ligacao_eletronica.md](/Users/csgoulart/dev/uniube/Vbrações-Esp-adxl-r01/docs/ligacao_eletronica.md).
2. Grave o firmware.
3. Observe no monitor serial o IP do ESP.
4. Conecte um notebook ou celular a rede `ADXL345-Lab`.
5. Abra a pagina principal do experimento em `http://192.168.4.1`.
6. Mova o sensor e acompanhe o grafico.

## Observacoes importantes

- O projeto foi escrito para ser **didatico**, e nao para aquisicao de alto desempenho.
- O sensor esta configurado em **100 Hz**.
- A interface web atualiza os dados por requisicoes HTTP periodicas.
- O breakout do ADXL345 deve ser alimentado em **3,3 V** para manter o sistema seguro e consistente.
- Se sua placa YD-ESP32-23 usar outro mapeamento USB/serial, ajuste apenas o `platformio.ini`; o codigo-fonte principal nao depende disso.

## Proximos passos sugeridos

- salvar amostras em CSV;
- incluir marcacao de tempo mais precisa;
- permitir ajuste da frequencia de amostragem via navegador;
- implementar FFT simples para demonstracao em aula;
- adicionar modo cliente Wi-Fi para integrar o ESP a rede do laboratorio.


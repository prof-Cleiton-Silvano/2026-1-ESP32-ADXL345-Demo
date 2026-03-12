# Ligacao eletronica: ESP32-S3 YD-ESP32-23 + ADXL345

## Objetivo

Orientar uma montagem simples, segura e replicavel para os alunos ligarem um modulo **ADXL345** ao **ESP32-S3** por **I2C**.

## Tensao de alimentacao

Use **3,3 V** em todo o conjunto.

- `ESP32-S3` trabalha em logica de 3,3 V.
- `ADXL345` e um sensor de 3,3 V.
- Mesmo quando o modulo comercial do ADXL345 aceita mais tensao na alimentacao, para aula e bancada a recomendacao aqui e **usar 3,3 V diretamente**.

## Ligacao recomendada

| ADXL345 | ESP32-S3 | Funcao |
|---|---|---|
| VCC | 3V3 | alimentacao |
| GND | GND | referencia comum |
| SDA | GPIO 8 | dados I2C |
| SCL | GPIO 9 | clock I2C |
| CS | 3V3 | seleciona modo I2C |
| SDO / ALT ADDRESS | GND | endereco I2C `0x53` |
| INT1 | nao ligar | opcional nesta etapa |
| INT2 | nao ligar | opcional nesta etapa |

## Esquema textual

```text
ESP32-S3 (YD-ESP32-23)         ADXL345
---------------------------    ----------------
3V3 -------------------------> VCC
GND -------------------------> GND
GPIO 8 (SDA) ---------------> SDA
GPIO 9 (SCL) ---------------> SCL
3V3 -------------------------> CS
GND -------------------------> SDO / ALT ADDRESS
```

## Observacoes praticas

- Os modulos ADXL345 normalmente ja possuem resistores de pull-up no barramento I2C.
- Se o seu modulo nao possuir pull-up, adicione resistores de **4,7 kohm** em `SDA` e `SCL` para `3,3 V`.
- Mantenha os fios curtos na bancada para reduzir ruido.
- Garanta que o **GND do sensor e o GND do ESP32-S3** estejam conectados.

## Conferencia antes de energizar

1. Verifique se `VCC` foi ligado em `3V3` e nao em `5V`.
2. Verifique se `CS` ficou em nivel alto para habilitar I2C.
3. Verifique se `SDO` ficou em `GND`, pois o firmware usa o endereco `0x53`.
4. Verifique continuidade do `GND`.
5. Confira se `SDA` e `SCL` nao foram invertidos.

## Sinais esperados

Depois de gravar o firmware e abrir o monitor serial, o sistema deve indicar:

- rede Wi-Fi criada;
- IP local do ESP32-S3;
- mensagem informando se o sensor foi detectado ou nao.

Se o sensor nao for detectado:

- revise alimentacao;
- revise `CS`;
- revise `SDO`;
- revise os pinos `GPIO 8` e `GPIO 9`;
- teste outro cabo USB-C;
- confirme que o modulo ADXL345 esta funcional.


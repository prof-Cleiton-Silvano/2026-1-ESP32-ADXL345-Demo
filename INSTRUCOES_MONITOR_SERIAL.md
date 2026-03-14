# Instruções para Visualizar o Monitor Serial

## ✅ CÓDIGO JÁ FOI COMPILADO E GRAVADO COM SUCESSO!

O upload foi concluído com sucesso:
- **Porta:** `/dev/cu.usbmodem5AE70270041`
- **Placa:** ESP32-S3 (QFN56) com 8MB PSRAM
- **MAC Address:** dc:b4:d9:13:8c:64

## 📋 CORREÇÕES JÁ APLICADAS NO CÓDIGO:

1. ✅ Delay de 3 segundos para USB CDC inicializar
2. ✅ Mensagens de teste repetidas no boot
3. ✅ Heartbeat (ponto) a cada 5 segundos
4. ✅ Debug detalhado do scan I2C
5. ✅ Mensagens de erro I2C com códigos explicados
6. ✅ Dados do sensor impressos a cada 1 segundo

## 🔧 COMO ABRIR O MONITOR SERIAL NO VS CODE:

### Opção 1: Pela barra de status (MAIS FÁCIL)
1. Olhe na **barra inferior** do VS Code
2. Clique no ícone que parece uma **tomada/plug** 🔌
3. O monitor serial abrirá automaticamente na porta correta

### Opção 2: Por comando
1. Pressione `Cmd+Shift+P` (Mac) ou `Ctrl+Shift+P` (Windows/Linux)
2. Digite: `PlatformIO: Serial Monitor`
3. Pressione Enter

### Opção 3: Pelo terminal integrado
1. Abra um novo terminal no VS Code
2. Execute:
```bash
cd "/Users/csgoulart/dev/uniube/Vbrações-Esp-adxl-r01"
~/.platformio/penv/bin/pio device monitor
```

## ⚡ PASSO CRÍTICO: PRESSIONAR RESET

**DEPOIS** de abrir o monitor serial:

1. **Pressione o botão RESET físico** na placa ESP32-S3
2. **Imediatamente** você deve ver as mensagens aparecerem no monitor

## 📊 O QUE VOCÊ DEVE VER:

```
>>> ESP32-S3 LIGADO - TESTE 1 <<<
>>> ESP32-S3 LIGADO - TESTE 2 <<<
>>> ESP32-S3 LIGADO - TESTE 3 <<<
>>> ESP32-S3 LIGADO - TESTE 4 <<<
>>> ESP32-S3 LIGADO - TESTE 5 <<<

=====================================
INICIANDO APLICACAO ADXL345
=====================================
[BOOT] setupApp iniciou
[BOOT] millis=3XXX

=====================================
SCAN I2C - Procurando dispositivos
=====================================
```

Se o **sensor ADXL345 estiver CONECTADO**, você verá:
```
  >> Dispositivo I2C encontrado em 0x53 (possivel ADXL345)
-------------------------------------
Total de dispositivos I2C encontrados: 1
=====================================

=== Iniciando deteccao do ADXL345 ===
Testando ADXL345 no endereco 0x53...
  DEVICE_ID lido: 0xE5 (esperado: 0xE5)
  >> ADXL345 encontrado em 0x53!
Configurando registradores do ADXL345...
  OK: POWER_CTL standby (0x2D=0x00)
  OK: DATA_FORMAT full-res (0x31=0x08)
  OK: BW_RATE 100 Hz (0x2C=0x0A)
  OK: POWER_CTL measure (0x2D=0x08)
SUCESSO: ADXL345 inicializado em 0x53.
...
[DATA] X=0.012g Y=0.004g Z=0.980g
```

Se o **sensor NÃO estiver conectado**, você verá:
```
AVISO: Nenhum dispositivo I2C encontrado!
Verifique as conexoes I2C:
  - SDA conectado ao GPIO 8
  - SCL conectado ao GPIO 9
  - GND e VCC conectados
  - Resistores pull-up (se necessario)
=====================================

=== Iniciando deteccao do ADXL345 ===
Testando ADXL345 no endereco 0x53...
ERRO I2C: Falha ao selecionar reg 0x00 em 0x53, erro=2
  Codigo de erro: 2 (0=sucesso, 1=buffer cheio, 2=NACK addr, 3=NACK data, 4=outro)
...
ERRO: ADXL345 nao respondeu com DEVICE_ID esperado.
  Verifique:
  - Conexoes I2C (SDA=GPIO8, SCL=GPIO9)
  - Alimentacao do sensor (3.3V)
  - Resistores pull-up no I2C
```

## 🔍 SE NÃO APARECER NADA NO MONITOR:

1. **Feche todos os monitores seriais abertos**
   - Arduino IDE
   - Outros terminais
   - Outros programas

2. **Verifique o cabo USB**
   - Alguns cabos são apenas para carga
   - Troque por outro cabo USB-C

3. **Reinstale o código com verbose**
```bash
cd "/Users/csgoulart/dev/uniube/Vbrações-Esp-adxl-r01"
~/.platformio/penv/bin/pio run -t upload -v
```

4. **Verifique se a placa está alimentada**
   - O LED deve estar aceso
   - Se não acender, problema de alimentação

5. **Tente segurar BOOT ao conectar**
   - Desconecte o USB
   - Segure o botão BOOT
   - Conecte o USB
   - Solte o BOOT após 2 segundos

## 🌐 VERIFICAR SE O WI-FI FOI CRIADO:

Mesmo se o serial não aparecer, o ESP32 deve criar a rede Wi-Fi:

1. Procure uma rede Wi-Fi chamada: **ADXL345-Lab**
2. Conecte usando a senha: **vibracoes123**
3. Abra no navegador: **http://192.168.4.1**

Se conseguir acessar a interface web, significa que:
- ✅ O código está rodando
- ✅ O problema é apenas na comunicação serial USB
- ✅ Você pode verificar o sensor pela interface web

## 📱 INFORMAÇÕES ADICIONAIS:

- **Porta Serial:** /dev/cu.usbmodem5AE70270041
- **Baud Rate:** 115200
- **Chip:** ESP32-S3 (QFN56) revision v0.2
- **MAC:** dc:b4:d9:13:8c:64
- **Flash:** 8MB com PSRAM

## ❓ AINDA COM PROBLEMAS?

Execute este comando para diagnóstico:
```bash
ls -la /dev/cu.* | grep usb
```

Se não aparecer `/dev/cu.usbmodem...`, o problema é:
- Driver USB não instalado
- Cabo USB defeituoso
- Porta USB do computador com problema

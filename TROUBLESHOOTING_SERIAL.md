# Troubleshooting - Monitor Serial não mostra nada

## Correções já aplicadas no código:

1. ✅ Aumentado delay de inicialização para 3 segundos
2. ✅ Adicionadas mensagens de teste repetidas
3. ✅ Removida espera por `Serial` que não funciona no ESP32-S3
4. ✅ Adicionado heartbeat (ponto a cada 5s) no loop
5. ✅ Habilitado debug level 3 no platformio.ini

## Passo a passo para compilar e monitorar:

### Opção 1: Usando VS Code (RECOMENDADO)

1. **Compile o projeto:**
   - Pressione `Ctrl+Shift+P` (ou `Cmd+Shift+P` no Mac)
   - Digite: `PlatformIO: Build`
   - Aguarde a compilação terminar

2. **Faça o upload:**
   - Pressione `Ctrl+Shift+P` (ou `Cmd+Shift+P` no Mac)
   - Digite: `PlatformIO: Upload`
   - **IMPORTANTE:** Aguarde a mensagem "SUCCESS" aparecer

3. **Abra o Monitor Serial:**
   - Pressione `Ctrl+Shift+P` (ou `Cmd+Shift+P` no Mac)
   - Digite: `PlatformIO: Serial Monitor`
   - **OU** clique no ícone de "tomada" na barra inferior do VS Code

### Opção 2: Usando Terminal

Se você tiver PlatformIO CLI instalado:

```bash
cd "/Users/csgoulart/dev/uniube/Vbrações-Esp-adxl-r01"

# Limpar build anterior
~/.platformio/penv/bin/platformio run -t clean

# Compilar
~/.platformio/penv/bin/platformio run

# Upload
~/.platformio/penv/bin/platformio run -t upload

# Monitor
~/.platformio/penv/bin/platformio device monitor
```

## Verificações CRÍTICAS:

### 1. Verifique a porta USB correta

No VS Code, clique no ícone de "tomada" na barra inferior e verifique se a porta está correta.
Geralmente será algo como:
- Mac: `/dev/cu.usbmodem*` ou `/dev/tty.usbmodem*`
- Windows: `COM3`, `COM4`, etc.

### 2. Feche outros monitores seriais

- Se o Arduino IDE estiver aberto com monitor serial, **FECHE**
- Se outro terminal estiver com monitor, **FECHE**
- Apenas UM programa pode acessar a porta serial por vez

### 3. Pressione o botão RESET após o upload

Depois que o upload terminar:
1. Abra o monitor serial PRIMEIRO
2. DEPOIS pressione o botão **RESET** físico na placa ESP32-S3
3. Você deve ver as mensagens aparecerem

### 4. Verifique se o cabo USB funciona

Alguns cabos USB são apenas para carga, não para dados.
- Teste com outro cabo USB-C
- Use um cabo que você já usou para programação

### 5. Teste com comando direto

Abra um terminal novo e tente:

```bash
# Liste as portas disponíveis
ls -la /dev/cu.* /dev/tty.*

# Ou se tiver screen instalado, conecte direto
screen /dev/cu.usbmodem* 115200

# Para sair do screen: Ctrl+A, depois K, depois Y
```

## O que você DEVE ver no monitor:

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
[BOOT] millis=XXXX

=====================================
SCAN I2C - Procurando dispositivos
=====================================
  >> Dispositivo I2C encontrado em 0x53 (possivel ADXL345)
-------------------------------------
Total de dispositivos I2C encontrados: 1
=====================================

=== Iniciando deteccao do ADXL345 ===
...
```

## Se AINDA não aparecer nada:

1. **O LED da placa está piscando durante o upload?**
   - Se NÃO: problema de conexão USB ou driver
   - Se SIM: continue

2. **O upload termina com "SUCCESS"?**
   - Se NÃO: problema de driver ou placa em modo errado
   - Se SIM: continue

3. **Tente apertar BOOT + RESET juntos, depois solte RESET, depois solte BOOT**

4. **Verifique drivers:**
   - Mac: geralmente não precisa
   - Windows: instale drivers CP210x ou CH340

5. **Verifique se a placa é ESP32-S3 mesmo:**
   - Algumas placas precisam de configuração diferente
   - Tente usar `board = esp32s3box` no platformio.ini

## Comando para verificar se a porta existe:

```bash
ls -la /dev/cu.* | grep -i usb
```

Se não aparecer nenhuma porta USB, o problema é de driver ou cabo.

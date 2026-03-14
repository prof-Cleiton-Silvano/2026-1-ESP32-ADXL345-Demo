#!/usr/bin/env python3
import serial
import time
import sys

PORT = '/dev/cu.usbmodem5AE70270041'
BAUDRATE = 115200
TIMEOUT = 10  # segundos

print(f"Abrindo porta {PORT} a {BAUDRATE} baud...")
print("=" * 60)

try:
    with serial.Serial(PORT, BAUDRATE, timeout=1) as ser:
        print(f"Porta aberta com sucesso!")
        print(f"Aguardando dados por {TIMEOUT} segundos...")
        print("=" * 60)
        print()

        start_time = time.time()
        line_count = 0

        while (time.time() - start_time) < TIMEOUT:
            if ser.in_waiting > 0:
                try:
                    line = ser.readline().decode('utf-8', errors='replace').strip()
                    if line:
                        print(line)
                        sys.stdout.flush()
                        line_count += 1
                except Exception as e:
                    print(f"Erro ao decodificar: {e}")
            else:
                time.sleep(0.1)

        print()
        print("=" * 60)
        print(f"Timeout atingido. Total de linhas recebidas: {line_count}")

        if line_count == 0:
            print()
            print("NENHUM DADO RECEBIDO!")
            print()
            print("Possíveis causas:")
            print("1. ESP32 não está rodando o código")
            print("2. Serial não está configurado corretamente")
            print("3. Problema com USB CDC no ESP32-S3")
            print("4. Pressione o botão RESET na placa e rode novamente")

except serial.SerialException as e:
    print(f"ERRO ao abrir porta: {e}")
    print()
    print("Verifique se:")
    print("- O cabo USB está conectado")
    print("- A porta está correta")
    print("- Nenhum outro programa está usando a porta")
    sys.exit(1)
except KeyboardInterrupt:
    print("\nInterrompido pelo usuário")
    sys.exit(0)

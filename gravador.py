import serial
import time
import csv
import sys

# --- CONFIGURAÇÃO ---
# Verifique qual porta COM sua BitDogLab está usando (Gerenciador de Dispositivos)
# No Windows: 'COM3', 'COM4', etc. No Linux/Mac: '/dev/ttyACM0'
SERIAL_PORT = 'COM9' 
BAUD_RATE = 115200
NOME_ARQUIVO = 'mudar_gesto.csv' # Mude o nome conforme o gesto que for gravar

try:
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
    print(f"Conectado na {SERIAL_PORT}. Aguardando dados...")
    print("Pressione Ctrl+C para parar e fechar o arquivo.")

    # Abre o arquivo CSV para escrita ('w' = write, 'a' = append)
    with open(NOME_ARQUIVO, mode='w', newline='') as file:
        writer = csv.writer(file)
        # Escreve o cabeçalho
        writer.writerow(['ax', 'ay', 'az'])
        
        while True:
            if ser.in_waiting > 0:
                try:
                    count = 0
                    while(count < 4000):
                        count = count + 1
                        # Lê a linha da serial, decodifica e remove espaços
                        line = ser.readline().decode('utf-8').strip()
                        
                        # Verifica se é uma linha de dados válida (contém vírgulas)
                        if ',' in line:
                            print(f"Gravando: {line}")
                            parts = line.split(',')
                            if len(parts) == 3:
                                writer.writerow(parts)

                    print("\nGravação finalizada!")
                    if 'ser' in locals() and ser.is_open:
                        ser.close()
                    print(f"Arquivo '{NOME_ARQUIVO}' salvo com sucesso.") 
                    sys.exit(0)   

                except UnicodeDecodeError:
                    pass # Ignora erros de transmissão eventuais

except KeyboardInterrupt:
    print("\nGravação finalizada!")
    if 'ser' in locals() and ser.is_open:
        ser.close()
    print(f"Arquivo '{NOME_ARQUIVO}' salvo com sucesso.")

except Exception as e:
    print(f"Erro: {e}")
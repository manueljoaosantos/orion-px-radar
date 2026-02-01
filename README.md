# 🛰️ ORION-PX Tactical Proximity Radar

Sistema de radar de proximidade baseado em Arduino Leonardo, display TFT ST7789 (240x320 SPI) e sensor ultrassónico HC-SR04.

O ORION-PX apresenta um radar animado com sweep dinâmico, deteção em tempo real (0–30 cm), escala visual calibrada, alerta de proximidade e ecrã de arranque estilo sistema tático.

---

## 🎬 Demo em Vídeo

Demonstração do sistema em funcionamento:

▶ https://www.youtube.com/shorts/j1l4HNpf5n8

---

## 🎯 Funcionalidades

- Radar animado com sweep contínuo
- Escala calibrada 0–30 cm
- Marcações visuais (10 / 20 / 30 cm)
- Deteção dinâmica em tempo real
- ALERT visual quando distância < 5 cm
- Boot screen animado
- Interface sem flicker
- Timeout de segurança no sensor ultrassónico

---

## 🧩 Hardware Utilizado

- Arduino Leonardo
- TFT ST7789 240x320 (SPI, 8 pinos)
- Sensor ultrassónico HC-SR04

---

## 🔌 Ligações

### 🟢 TFT ST7789

| TFT | Arduino Leonardo |
|------|------------------|
| SDA (MOSI) | ICSP - MOSI |
| SCL (SCK)  | ICSP - SCK |
| CS         | D7 |
| DC         | D6 |
| RST        | D5 |
| VCC        | 3.3V |
| BL         | 3.3V |
| GND        | GND |

> ⚠️ No Leonardo o SPI está disponível no conector ICSP.

---

### 🔵 HC-SR04

| HC-SR04 | Arduino Leonardo |
|----------|------------------|
| VCC      | 5V |
| GND      | GND |
| TRIG     | D3 |
| ECHO     | D2 |

> Recomenda-se divisor de tensão no pino ECHO para maior proteção do microcontrolador.

---

## 📐 Escala do Radar

- 0 cm → centro
- 15 cm → meio do radar
- 30 cm → limite externo
- > 30 cm → não mostrado

---

## 🧠 Lógica do Sistema

1. Sweep desenhado e apagado dinamicamente
2. Medição de distância com `pulseIn()` com timeout
3. Mapeamento linear 0–30 cm → raio do radar
4. Alvo desenhado e removido corretamente
5. Atualização parcial do ecrã para evitar flicker

---

## 🚀 Como Utilizar

1. Instalar bibliotecas:
   - Adafruit GFX
   - Adafruit ST7735 and ST7789
2. Ligar o hardware conforme esquema
3. Fazer upload do firmware
4. Sistema inicia com boot screen
5. Radar entra em modo operacional

---

## 🛡️ Versão

**ORION-PX Tactical Radar**  
Firmware v1.0

---

## 📌 Evoluções Futuras

- Servo para varrimento físico real
- Buzzer sonar
- Logging via Serial
- Caixa 3D personalizada
- Alimentação por bateria
- Interface com múltiplos modos

---

🛰️ ORION-PX – SYSTEM ONLINE

# WorkBalance ESP – Estação Inteligente de Bem-Estar no Home Office

Este projeto foi desenvolvido para a **Global Solution – Edge Computing 2025**, abordando o tema *O Futuro do Trabalho* através de uma solução IoT com ESP32, sensores ambientais e comunicação MQTT integrada a um serviço externo (Mosquitto).

A proposta demonstra como tecnologias de automação e Internet das Coisas podem promover **saúde, produtividade e bem-estar no trabalho remoto**, permitindo pausas inteligentes baseadas no ambiente e no tempo contínuo de atividade.

---

## 📌 1. Problema Identificado

Com a expansão do home office e estudos remotos, muitas pessoas passam longos períodos:

- Sentadas sem pausas adequadas  
- Em ambientes quentes, abafados ou escuros  
- Sob fadiga sem perceber  

Esses fatores reduzem produtividade, causam estresse, cansaço mental e problemas de saúde física.

O desafio escolhido foi:  
➡️ **Como a IoT pode ajudar profissionais remotos a manterem saúde e equilíbrio no ambiente de trabalho?**

---

## 📌 2. Solução Proposta: WorkBalance ESP

Criamos uma estação IoT com **ESP32**, capaz de:

### ✔ Monitorar o ambiente:
- **Temperatura e umidade** (DHT22)  
- **Luminosidade** (LDR + divisor de tensão)

### ✔ Tomar decisões automáticas:
- LED **verde** → ambiente confortável  
- LED **amarelo** → desconforto ambiental (calor ou baixa luz)  
- LED **vermelho** + **buzzer** → tempo contínuo de trabalho excedido (pausa sugerida)

### ✔ Comunicar-se via MQTT com Mosquitto:
- Publicação periódica de dados no tópico:  
  `workbalance/sala1/sensores`
- Evento de pausa no tópico:  
  `workbalance/sala1/eventos`

### ✔ Interação do usuário:
- Botão físico para confirmar pausa  
- Backend recebe esses dados em tempo real

Essa solução mostra como IoT + automação podem criar ambientes de trabalho mais humanos, saudáveis e eficientes.

---

## 📡 3. Comunicação IoT (MQTT)

A aplicação utiliza o broker público:

```
broker: test.mosquitto.org
porta: 1883
```

### 📍 Tópicos utilizados

#### ➤ `workbalance/sala1/sensores`
Formato do payload:
```json
{
  "temperatura": 26.5,
  "umidade": 40,
  "luz": 1800,
  "millis": 123456
}
```

#### ➤ `workbalance/sala1/eventos`
```json
{
  "evento": "pausa_sugerida"
}
```

Ou

```json
{
  "evento": "pausa_realizada"
}
```

---

## 🔧 4. Componentes Utilizados (Wokwi)

- ESP32 DevKit  
- Sensor DHT22  
- LDR + resistor 10kΩ  
- 3 LEDs (verde, amarelo, vermelho)  
- Resistores 220Ω  
- Buzzer ativo  
- Botão (push button)  
- Protoboard  
- Conexões GND/VCC

---

## ⚙️ 5. Código-Fonte (ESP32)

### Arquivo principal:
`/wifi-scan.ino`

O código está comentado e organizado, incluindo:

- Conexão Wi-Fi  
- Configuração MQTT  
- Leitura dos sensores  
- Lógica de decisão automática  
- Envio de mensagens MQTT  
- Feedback via LEDs e buzzer  

---

## 🖥️ 6. Simulação Wokwi (30 pts)

A simulação completa pode ser acessada no link:

👉 **https://wokwi.com/projects/448275666988089345**

Ela demonstra:

✔ sensores funcionando  
✔ atuadores respondendo automaticamente  
✔ comunicação MQTT real via Mosquitto  
✔ lógica de pausa inteligente  

---

## 📽️ 7. Vídeo Explicativo (50 pts)

O vídeo (máx. 3 minutos) deve apresentar:

1. O problema e sua relevância  
2. A solução e arquitetura  
3. Demonstração no Wokwi  
4. Mensagens MQTT chegando via Mosquitto  
5. Impacto no futuro do trabalho  

**https://youtu.be/FFtzLB3NX4Q**

---

## 📦 8. Repositório GitHub

Código, documentação e materiais do projeto:

👉 **https://github.com/ManoFelpo/GS-Edge.git**

---

## 👤 9. Integrantes do Grupo

**Felipe Santos Nunes – RM563919**

---

## 🧠 10. Impacto no Futuro do Trabalho

A solução contribui diretamente para:

- Redução de fadiga e estresse  
- Melhora da produtividade  
- Criação de ambientes inteligentes  
- Automação de bem-estar no home office  
- Prevenção de problemas ligados à ergonomia e saúde mental  

Representa uma aplicação real e relevante do conceito de Edge Computing associado à IoT e automação.

---

## 📎 11. Como Replicar o Projeto

### 1️⃣ Abrir o link do Wokwi:  
https://wokwi.com/projects/448275666988089345

### 2️⃣ Editar o Wi-Fi e broker MQTT se necessário

### 3️⃣ Para visualizar os dados MQTT:
No terminal:

```bash
mosquitto_sub -h test.mosquitto.org -t workbalance/sala1/sensores
mosquitto_sub -h test.mosquitto.org -t workbalance/sala1/eventos
```

### 4️⃣ Ou usar um dashboard MQTT (Node-RED, MQTT Explorer etc.)

---

## ✔ Projeto Finalizado

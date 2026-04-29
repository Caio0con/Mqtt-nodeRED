# MQTT + Node-RED

## Sobre
Projeto de integração MQTT com Node-RED e sensores (Arduino). Contém flows do Node-RED (`flows.json`), código do sensor (`MQTT-01 - SENSORES Copy/sketch.ino`) e imagens do diagrama e interface.

## Estrutura principal
- `flows.json` - fluxo do Node-RED (importar em Node-RED)
- `MQTT-01 - SENSORES Copy/` - sketch Arduino e arquivos do projeto
- `fluxo.png`, `Tela projeto.png` - imagens de referência

## Pré-requisitos
- Node.js e Node-RED instalados
- Broker MQTT (p.ex. Mosquitto local ou broker público como HiveMQ)
- Arduino IDE (para carregar o sketch)

## Como usar
1. Preparar um broker MQTT (local ou nuvem). Se usar Mosquitto, instale e inicie o serviço localmente; ou configure um broker HiveMQ e anote host/porta/credenciais.
2. Importar o arquivo `flows.json` no Node-RED: abra o editor do Node-RED, menu → Import → Colar arquivo e importe o conteúdo de `flows.json`.
3. Iniciar o Node-RED e verificar os nós importados. Ajuste parâmetros de conexão MQTT nos nós se necessário (host, porta, usuário/senha).
4. Abrir o sketch Arduino em `MQTT-01 - SENSORES Copy/sketch.ino`, ajustar as credenciais Wi‑Fi e os dados do broker MQTT, e carregar no hardware.
5. Monitorar tópicos MQTT e a interface do Node-RED (dashboard, debug) para verificar mensagens e sensores.

## Imagens
Abaixo há referências visuais do projeto. Substitua pelos seus screenshots se desejar.

Diagrama do fluxo:

![Diagrama do fluxo](./fluxo.png)

Tela do projeto:

![Tela do projeto](./TelaProjeto.png)


<!-- ## Observações
- Contato para suporte: Caioocon@gmail.com -->

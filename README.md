# Controle PWM de Motor com Temperatura, Corrente e EmonCMS

Controla um motor por PWM, monitora corrente e temperatura por termopar e envia dados de processo a um endpoint EmonCMS.

> **Hardware alvo presumido:** ESP32. A identificação foi inferida a partir das APIs, bibliotecas e pinagem usadas no código; valide a fiação antes de energizar o circuito.

## Hardware

- ESP32
- Driver/controlador de motor
- Sensor de corrente analógico
- Termopar tipo K
- Módulo MAX6675

## Dependências

### Bibliotecas externas
- `max6675.h` — Biblioteca MAX6675 compatível com `max6675.h`

### Bibliotecas do core/framework
- `WiFi.h` — fornecida pelo core/framework da placa
- `HTTPClient.h` — fornecida pelo core/framework da placa

## Configuração segura

Antes de compilar, substitua os placeholders necessários **somente no seu ambiente local**. Não faça commit de credenciais ou identificadores reais:

- `YOUR_EMONCMS_API_KEY`
- `YOUR_EMONCMS_HOST`
- `YOUR_WIFI_PASSWORD`
- `YOUR_WIFI_SSID`

## Como executar

1. Instale o suporte de placa para **ESP32** na Arduino IDE 2.x ou ambiente compatível.
2. Instale as bibliotecas externas listadas acima, quando houver.
3. Preencha os placeholders de configuração com valores do seu ambiente local.
4. Abra `EMONCMSBanga.ino` na Arduino IDE.
5. Selecione a placa e a porta serial corretas.
6. Compile e faça o upload do firmware.
7. Abra o Monitor Serial em **115200 baud** para acompanhar logs e diagnóstico.

## Estrutura do projeto

- `EMONCMSBanga.ino` — firmware principal.

## Boas práticas

- Mantenha SSIDs, senhas, tokens, chaves de API, endereços de dispositivos e endpoints privados fora do Git.
- Revise limites elétricos, níveis lógicos, alimentação e pinagem antes de conectar sensores, motores ou módulos.
- Para uso contínuo, considere mover configurações sensíveis para um arquivo local ignorado pelo Git ou para armazenamento seguro em runtime.

## Status

Código organizado para portfólio a partir de um protótipo Arduino existente. Dependências e hardware foram inferidos estaticamente; recomenda-se uma compilação e teste em bancada com o hardware real.

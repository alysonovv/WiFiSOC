# WiFiDemoSOC — Painel educacional de riscos em Wi-Fi público (ESP32-C3)

Demonstração **fechada e com consentimento** que mostra, num painel estilo SOC,
o que o administrador de um Wi-Fi público consegue observar: endereços **MAC**,
**destinos** que os aparelhos consultam (via DNS), **categorias** de serviço
(mensageiros, redes sociais, **bancos**…) e **horários** de conexão/atividade.

> O objetivo é ensinar *"não use serviços pessoais em Wi-Fi aberto"* — mostrando
> o rastro, não espionando ninguém.

---

## ⚠️ Escopo ético e legal (leia antes de ligar)

Este projeto registra atividade **apenas de dispositivos que tocaram em
"Aceito participar"** no portal. Use-o somente com:

- **os seus próprios aparelhos**, ou
- **voluntários informados**, em laboratório / sala fechada.

**NÃO faça:**

- ❌ **Não transmita em local público** nem deixe estranhos se conectarem para
  coletar dados deles. Capturar dados de terceiros sem consentimento é **ilegal**
  (no Brasil: LGPD, Marco Civil da Internet e Lei 9.296/96 — interceptação) e
  antiético, mesmo "para fins educacionais".
- ❌ **Não nomeie a rede como um estabelecimento real** ("Café X WiFi", "Shopping…").
  Imitar uma rede legítima configura *evil twin* / fraude.
- ❌ **Não dê uplink/internet ao ESP** com o objetivo de capturar o tráfego real
  de quem passa. O projeto é propositalmente **sem internet**.

O ESP **não intercepta conteúdo** (tudo é HTTPS). Ele só vê **metadados**
(domínios consultados, MAC, horários) — que é exatamente a lição.

---

## Como funciona

```
  [Celular do voluntário] --Wi-Fi aberto--> [ESP32-C3]
        |  consulta DNS (ex.: whatsapp.net)      |
        |--------------------------------------->|  servidor DNS "sinkhole":
        |                                         |   registra o domínio e responde
        |                                         |   apontando tudo p/ 192.168.4.1
        |  abre o portal de CONSENTIMENTO  <------|  (captive portal)
        '-- toca "Aceito participar" ------------>|  a partir daqui a atividade é logada

  [PC/analista] --Wi-Fi aberto--> [ESP32-C3] : http://192.168.4.1/admin  (login) -> painel SOC
```

1. **Ponto de acesso aberto** (`WiFi.softAP`, sem senha), isolado — **sem rota**
   para a sua rede e sem internet.
2. **Servidor DNS próprio** na porta 53: responde a qualquer domínio com o IP do
   próprio ESP (é o que faz o portal aparecer) e, de quebra, **registra o domínio
   consultado**. É assim que sabemos que o aparelho "procurou" WhatsApp, Instagram,
   um banco, etc.
3. **Portal de consentimento**: o aparelho só tem sua **atividade registrada**
   depois de aceitar. Conexão/desconexão (MAC + horário) é sempre anotada.
4. **Correlação IP↔MAC** pela tabela de leases do DHCP do próprio ESP
   (`esp_wifi_ap_get_sta_list` + `esp_netif_dhcps_get_clients_by_mac`).
5. **Classificação** por palavra-chave do domínio → serviço + categoria
   (editável em `config.h`/`WiFiDemoSOC.ino`). A categoria **"Serviços Financeiros"**
   é destacada em vermelho no painel.
6. **Rotação de 24 h**: a cada `RESET_HOURS` horas a coleta é **zerada** (eventos,
   contadores e consentimentos), para não sobrecarregar a RAM/flash. Os dados ficam
   só na **RAM** (um reboot também limpa tudo) — nada é gravado na flash.
7. **Relógio**: sincronizado pelo **navegador do analista** no login (o ESP fica
   totalmente isolado, sem precisar de NTP/internet). As datas/horas são
   formatadas no fuso do próprio navegador.

### O que é capturado × o que NÃO é

| Capturado (metadados) | Não capturado |
|---|---|
| MAC do aparelho, IP atribuído | Conteúdo de mensagens/páginas (HTTPS) |
| Domínios consultados por DNS | Senhas, textos digitados |
| Serviço/categoria inferidos | Tráfego de quem usa DNS privado/DoH (escapa — *e isso é outra lição*) |
| Horários de conexão/desconexão/atividade | Tráfego que não passa pelo ESP (sem uplink, não há NAT) |

---

## Requisitos

- **Placa:** ESP32-C3 SuperMini.
- **Arduino IDE** com o core **arduino-esp32 3.x** (o projeto usa APIs do IDF 5.x).
- **Bibliotecas:** nenhuma externa. Tudo é nativo do core (`WiFi`, `WebServer`,
  `WiFiUdp`, `esp_wifi`, `esp_netif`).

## Arquivos

```
WiFiDemoSOC/
  WiFiDemoSOC.ino   # firmware (AP, DNS logger, auth, API, rotação 24h)
  config.h          # ajustes: SSID, login/senha, limites, RESET_HOURS
  webpages.h        # portal de consentimento, login e painel SOC (sem CDN)
README.md
preview.html        # prévia do painel (dados FICTÍCIOS) p/ abrir no PC
```

## Passo a passo no Arduino IDE

1. Copie a pasta `WiFiDemoSOC/` para onde você guarda seus sketches e abra
   `WiFiDemoSOC.ino` (o IDE abre `config.h` e `webpages.h` em abas).
2. **Edite `config.h`:** troque `ADMIN_PASS` por uma **senha descartável**
   (o tráfego é HTTP puro) e, se quiser, o `AP_SSID` (mantenha um nome de teste).
3. **Selecione a placa:** *Tools → Board →* **ESP32C3 Dev Module**.
4. **Ative a saída serial USB:** *Tools →* **USB CDC On Boot: Enabled**
   (sem isso o Serial Monitor pode não mostrar nada no C3).
5. Escolha a porta COM e clique em **Upload**.
6. Abra o **Serial Monitor** em **115200**. Deve aparecer algo como:
   `[AP] 'Monitoramento_DEMO' (aberta) em 192.168.4.1`.

## Conduzindo a demonstração

1. No **celular de teste** (seu, ou de um voluntário que concordou): conecte-se à
   rede aberta. Deve abrir o **portal de consentimento** — leia e toque em
   **"Aceito participar"**.
2. Abra alguns apps nesse celular (WhatsApp, Instagram…). Sem internet eles não
   carregam, mas **disparam consultas DNS** — é isso que o painel mostra. (Só para
   a aula, evite apps bancários reais; o nome do banco apareceria no feed.)
3. No **PC ou num segundo aparelho**, conecte-se à mesma rede aberta e acesse
   **`http://192.168.4.1/admin`**. Faça login com o usuário/senha do `config.h`.
4. O painel sincroniza o relógio automaticamente e passa a mostrar, ao vivo:
   KPIs, gráfico de categorias, serviços no donut, tabela de dispositivos e o
   **feed de atividade**.

## Limitações e segurança (honestas)

- **Sem HTTPS:** login e painel trafegam em HTTP puro na rede aberta. Use senha
  **descartável** e nunca reutilize credenciais reais. É aceitável só por ser
  ambiente de teste fechado.
- **Dados em RAM:** reinício/queda de energia zera tudo (além do reset de 24 h).
  Se quiser persistir entre reboots, dá para adicionar LittleFS depois (há custo
  de desgaste de flash — por isso o padrão é não gravar).
- **Captura de DNS depende do aparelho** usar o ESP como servidor DNS (o padrão do
  DHCP). Aparelhos com **DNS privado/DoH** não aparecem — ótimo ponto para a aula.
- **Classificação por substring** é aproximada e editável; pode gerar falso
  positivo/negativo. Ajuste a tabela `SVCS[]` conforme sua demonstração.
- **IP↔MAC** usa a tabela de leases do DHCP; em casos de corrida (aparelho que
  consulta DNS antes do lease aparecer) o MAC pode sair como `(resolvendo)` por um
  instante.

## Checklist ético antes de ligar

- [ ] A rede está num ambiente **fechado** (não é um ponto público real).
- [ ] O SSID **não imita** nenhuma rede/empresa existente.
- [ ] Todos que vão conectar **sabem e concordam** (ou são aparelhos seus).
- [ ] Ninguém vai usar **serviços pessoais reais** (banco, e-mail) na demo.
- [ ] Ao terminar, você vai **desligar** o AP.

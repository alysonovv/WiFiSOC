// ============================================================================
//  WiFiDemoSOC  —  Painel educacional "SOC" para conscientizacao sobre
//  os riscos de redes Wi-Fi publicas.  Alvo: ESP32-C3 SuperMini.
//  Core: arduino-esp32 3.x  (usa APIs esp_netif/esp_wifi do IDF 5.x)
//  Bibliotecas: TODAS nativas do core (nenhuma instalacao extra).
// ----------------------------------------------------------------------------
//  >>> USO ETICO — LEIA <<<
//  Isto e uma DEMONSTRACAO FECHADA. Registra atividade APENAS de dispositivos
//  que tocaram em "Aceito participar" no portal (consentimento). Destina-se a
//  seus proprios aparelhos ou a voluntarios informados, em laboratorio.
//  NAO transmita em local publico e NAO use o nome de uma rede/empresa real:
//  capturar dados de terceiros sem consentimento e ilegal (LGPD, Marco Civil,
//  Lei 9.296/96) alem de antietico. O ESP nao tem uplink: nao ha internet nem
//  interceptacao de conteudo — so metadados (DNS/MAC/horarios), exatamente a
//  licao que queremos mostrar.
// ============================================================================
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiUdp.h>
#include <time.h>
#include <sys/time.h>
#include <ctype.h>
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_random.h"
#include "config.h"
#include "webpages.h"

// ------------------------------- Categorias --------------------------------
enum { C_MSG, C_SOC, C_FIN, C_STR, C_SHOP, C_SYS, C_OUT, NCAT };
const char* CAT_NAMES[NCAT] = {
  "Mensageiros","Redes Sociais","Servicos Financeiros",
  "Streaming","Compras","Sistema/Nuvem","Outros"
};

// Servico -> categoria + palavras-chave (substring no dominio, minusculo).
// Terminar cada lista de kws implicitamente (posicoes restantes ficam nullptr).
struct Svc { const char* name; uint8_t cat; const char* kws[18]; };
const Svc SVCS[] = {
  {"WhatsApp",    C_MSG, {"whatsapp"}},
  {"Telegram",    C_MSG, {"telegram","t.me"}},
  {"Messenger",   C_MSG, {"messenger"}},
  {"Instagram",   C_SOC, {"instagram","cdninstagram"}},
  {"Facebook",    C_SOC, {"facebook","fbcdn","fbsbx"}},
  {"TikTok",      C_SOC, {"tiktok","tiktokcdn","musical.ly"}},
  {"X/Twitter",   C_SOC, {"twitter","twimg"}},
  {"YouTube",     C_STR, {"youtube","googlevideo","ytimg"}},
  {"Netflix",     C_STR, {"netflix","nflxvideo","nflximg"}},
  {"Spotify",     C_STR, {"spotify","scdn.co"}},
  {"Bancos/PIX",  C_FIN, {"bancodobrasil","bb.com.br","caixa.gov","bradesco","itau",
                          "santander","nubank","nu.com.br","c6bank","picpay",
                          "mercadopago","pagseguro","pagbank","bancointer","safra","sicoob"}},
  {"Compras",     C_SHOP,{"mercadolivre","mercadolibre","amazon","shopee","aliexpress",
                          "magazineluiza","magalu","americanas"}},
  {"Google",      C_SYS, {"google","gstatic","googleapis","gvt1","gvt2"}},
  {"Apple",       C_SYS, {"apple","icloud","mzstatic","aaplimg"}},
  {"Microsoft",   C_SYS, {"microsoft","msftconnect","msftncsi","windowsupdate","live.com","outlook"}},
};
const int NSVC = sizeof(SVCS) / sizeof(SVCS[0]);

// ------------------------------- Estruturas --------------------------------
struct Device {
  char mac[18]; char ip[16];
  uint32_t firstMs, lastMs;
  bool active, consent, used;
  uint16_t dns;
};
struct Ev {
  uint32_t ms; uint8_t ty;          // 0=conexao 1=desconexao 2=DNS 3=consentimento
  char mac[18]; char ip[16]; char dom[48];
  int8_t svc; uint8_t cat;
};
struct Sess { char tok[33]; uint32_t exp; };

// ------------------------------- Globais -----------------------------------
WebServer   server(80);
WiFiUDP     dnsUdp;
IPAddress   apIP(192,168,4,1);
esp_netif_t* apNetif = nullptr;

Device   devs[MAX_DEVICES];
Ev       ring[MAX_EVENTS];
uint16_t ringHead = 0;
uint32_t ringCount = 0;                 // total de eventos desde o ultimo reset
uint16_t catCount[NCAT];
uint16_t svcCount[32];                  // >= NSVC
uint32_t dnsCount = 0, bankHits = 0;
Sess     sessions[4];

double   clockBaseEpochMs = 0;          // Date.now() do navegador do analista
uint32_t clockBaseMs = 0;               // millis() no instante da sincronizacao
bool     clockSet = false;

uint32_t lastResetMs = 0, lastLeaseMs = 0;

// ------------------------------- Prototipos --------------------------------
void logDns(IPAddress cli, const String& domain);
void refreshLeases();

// ------------------------------- Utilidades --------------------------------
void macFmt(const uint8_t* m, char* out) {
  snprintf(out, 18, "%02X:%02X:%02X:%02X:%02X:%02X", m[0],m[1],m[2],m[3],m[4],m[5]);
}
int64_t evEpoch(uint32_t ms) {                 // epoch ms do evento (0 se sem relogio)
  if (!clockSet) return 0;
  return (int64_t)(clockBaseEpochMs + (double)((int32_t)(ms - clockBaseMs)));
}
String i64(int64_t v) { char b[24]; snprintf(b, sizeof b, "%lld", (long long)v); return String(b); }
String jesc(const char* s) {                   // escapa string p/ JSON
  String o; for (; *s; ++s) { char c = *s;
    if (c=='"'||c=='\\') { o += '\\'; o += c; }
    else if ((uint8_t)c >= 32) o += c; }
  return o;
}

// ------------------------------- Dispositivos ------------------------------
Device* findByMac(const char* mac) {
  for (auto& d : devs) if (d.used && !strcmp(d.mac, mac)) return &d; return nullptr;
}
Device* findByIp(const char* ip) {
  if (!ip || !ip[0]) return nullptr;
  for (auto& d : devs) if (d.used && !strcmp(d.ip, ip)) return &d; return nullptr;
}
Device* newDevice() {
  for (auto& d : devs) if (!d.used) { memset(&d,0,sizeof d); d.used=true; d.firstMs=millis(); d.lastMs=millis(); return &d; }
  Device* o = &devs[0];                         // cheio: reaproveita o inativo mais antigo
  for (auto& d : devs) if (!d.active && d.lastMs < o->lastMs) o = &d;
  memset(o,0,sizeof *o); o->used=true; o->firstMs=millis(); o->lastMs=millis(); return o;
}
Device* findOrCreateByMac(const char* mac) {
  Device* d = findByMac(mac); if (d) return d;
  d = newDevice(); strncpy(d->mac, mac, 17); return d;
}

// ------------------------------- Eventos -----------------------------------
void pushEvent(const Ev& e) { ring[ringHead] = e; ringHead = (ringHead+1) % MAX_EVENTS; ringCount++; }
void addEvent(uint8_t ty, const char* mac, const char* ip, const char* dom, int svc, uint8_t cat) {
  Ev e; memset(&e,0,sizeof e); e.ms = millis(); e.ty = ty; e.svc = svc; e.cat = cat;
  if (mac) strncpy(e.mac, mac, 17);
  if (ip)  strncpy(e.ip,  ip, 15);
  if (dom) strncpy(e.dom, dom, 47);
  pushEvent(e);
}

// Classifica um dominio em servico (indice) + categoria.
void classify(const char* dom, int& svc, uint8_t& cat) {
  char low[96]; int i = 0; for (; dom[i] && i < 95; ++i) low[i] = (char)tolower((unsigned char)dom[i]); low[i] = 0;
  for (int s = 0; s < NSVC; ++s)
    for (int k = 0; k < 18 && SVCS[s].kws[k]; ++k)
      if (strstr(low, SVCS[s].kws[k])) { svc = s; cat = SVCS[s].cat; return; }
  svc = -1; cat = C_OUT;
}

// ------------------------------- Leases (IP<->MAC) -------------------------
// esp_netif_dhcps_get_clients_by_mac: MAC entram, IP saem. Primeiro pegamos os
// MACs conectados (esp_wifi_ap_get_sta_list) e depois seus IPs no DHCP server.
void refreshLeases() {
  if (!apNetif) return;
  wifi_sta_list_t sl; if (esp_wifi_ap_get_sta_list(&sl) != ESP_OK) return;
  if (sl.num <= 0) return;
  int num = sl.num; if (num > MAX_DEVICES) num = MAX_DEVICES;
  esp_netif_pair_mac_ip_t pairs[MAX_DEVICES];
  for (int i = 0; i < num; ++i) memcpy(pairs[i].mac, sl.sta[i].mac, 6);
  if (esp_netif_dhcps_get_clients_by_mac(apNetif, num, pairs) != ESP_OK) return;
  for (int i = 0; i < num; ++i) {
    char macs[18]; macFmt(pairs[i].mac, macs);
    Device* d = findOrCreateByMac(macs); if (!d) continue;
    d->active = true;
    uint32_t a = pairs[i].ip.addr;
    if (a) {
      IPAddress ip(a & 0xFF, (a>>8)&0xFF, (a>>16)&0xFF, (a>>24)&0xFF);
      ip.toString().toCharArray(d->ip, sizeof d->ip);
    }
  }
}

// ------------------------------- Eventos de Wi-Fi (AP) ---------------------
void onWiFiEvent(arduino_event_id_t ev, arduino_event_info_t info) {
  if (ev == ARDUINO_EVENT_WIFI_AP_STACONNECTED) {
    char m[18]; macFmt(info.wifi_ap_staconnected.mac, m);
    Device* d = findOrCreateByMac(m); d->active = true; d->lastMs = millis();
    addEvent(0, m, nullptr, nullptr, -1, C_OUT);
  } else if (ev == ARDUINO_EVENT_WIFI_AP_STADISCONNECTED) {
    char m[18]; macFmt(info.wifi_ap_stadisconnected.mac, m);
    Device* d = findByMac(m); if (d) { d->active = false; d->lastMs = millis(); }
    addEvent(1, m, d ? d->ip : nullptr, nullptr, -1, C_OUT);
  }
}

// ------------------------------- Servidor DNS (sinkhole + log) -------------
void handleDns() {
  int len = dnsUdp.parsePacket(); if (len <= 0) return;
  static uint8_t buf[512];
  if (len > (int)sizeof buf) len = sizeof buf;
  int n = dnsUdp.read(buf, len); if (n < 12) return;
  IPAddress cli = dnsUdp.remoteIP(); uint16_t cport = dnsUdp.remotePort();

  // extrai o QNAME (primeira pergunta)
  String domain; int pos = 12;
  while (pos < n) {
    uint8_t l = buf[pos++]; if (l == 0) break; if (pos + l > n) break;
    if (domain.length()) domain += '.';
    for (int k = 0; k < l; ++k) domain += (char)buf[pos++];
    if (domain.length() > 120) break;
  }
  uint16_t qtype = (pos + 1 < n) ? ((buf[pos] << 8) | buf[pos+1]) : 1;
  int qend = pos + 4; if (qend > n) qend = n;

  // monta resposta apontando tudo para o proprio ESP (captive portal)
  static uint8_t resp[600]; int r = 0;
  memcpy(resp, buf, qend); r = qend;
  resp[2] = 0x81; resp[3] = 0x80;              // QR=1, RD, RA
  resp[6] = 0; resp[7] = (qtype == 1) ? 1 : 0; // ANCOUNT (so respondemos A)
  resp[8]=0; resp[9]=0; resp[10]=0; resp[11]=0;
  if (qtype == 1) {
    resp[r++]=0xC0; resp[r++]=0x0C;            // ponteiro p/ o nome (offset 12)
    resp[r++]=0x00; resp[r++]=0x01;            // TYPE A
    resp[r++]=0x00; resp[r++]=0x01;            // CLASS IN
    resp[r++]=0x00; resp[r++]=0x00; resp[r++]=0x00; resp[r++]=0x3C; // TTL 60
    resp[r++]=0x00; resp[r++]=0x04;            // RDLENGTH
    resp[r++]=apIP[0]; resp[r++]=apIP[1]; resp[r++]=apIP[2]; resp[r++]=apIP[3];
  }
  dnsUdp.beginPacket(cli, cport); dnsUdp.write(resp, r); dnsUdp.endPacket();

  if (domain.length()) logDns(cli, domain);
}

void logDns(IPAddress cli, const String& domain) {
  Device* d = findByIp(cli.toString().c_str());
  if (!d) { refreshLeases(); d = findByIp(cli.toString().c_str()); }
  // Trava de consentimento (runtime; evita a armadilha de "#if true" no C++).
  if (CONSENT_REQUIRED && (!d || !d->consent)) return;   // so registra quem consentiu
  int svc; uint8_t cat; classify(domain.c_str(), svc, cat);
  dnsCount++; catCount[cat]++; if (svc >= 0) svcCount[svc]++;
  if (cat == C_FIN) bankHits++;
  if (d) { d->dns++; d->lastMs = millis(); }
  addEvent(2, d ? d->mac : nullptr, d ? d->ip : cli.toString().c_str(), domain.c_str(), svc, cat);
}

// ------------------------------- Sessao / Auth -----------------------------
void makeTok(char* out) { const char* hx="0123456789abcdef";
  for (int i=0;i<32;++i) out[i]=hx[esp_random()&0xF]; out[32]=0; }
void storeSess(const char* tok) {
  int slot=0; uint32_t oldest=0xFFFFFFFF;
  for (int i=0;i<4;++i){ if(sessions[i].exp==0){slot=i;break;} if(sessions[i].exp<oldest){oldest=sessions[i].exp;slot=i;} }
  strncpy(sessions[slot].tok, tok, 33); sessions[slot].exp = millis() + 1800000UL;
}
String cookieTok() {
  String c = server.header("Cookie"); int p = c.indexOf("SID="); if (p < 0) return "";
  p += 4; int e = c.indexOf(';', p); if (e < 0) e = c.length(); return c.substring(p, e);
}
bool checkAuth() {
  String t = cookieTok(); if (t.length() < 8) return false;
  for (int i=0;i<4;++i) if (sessions[i].exp > millis() && t == sessions[i].tok) return true;
  return false;
}
bool requireAuth() {
  if (checkAuth()) return true;
  server.sendHeader("Location", "/admin"); server.send(302, "text/plain", ""); return false;
}

// ------------------------------- Handlers HTTP -----------------------------
void handleRoot() {
  Device* d = findByIp(server.client().remoteIP().toString().c_str());
  server.send_P(200, "text/html", (d && d->consent) ? THANKS_HTML : CONSENT_HTML);
}
void handleConsent() {
  IPAddress ip = server.client().remoteIP(); refreshLeases();
  Device* d = findByIp(ip.toString().c_str());
  if (!d) { d = newDevice(); ip.toString().toCharArray(d->ip, 16); strncpy(d->mac, "(resolvendo)", 17); }
  if (!d->consent) { d->consent = true; addEvent(3, d->mac, d->ip, nullptr, -1, C_OUT); }
  server.send_P(200, "text/html", THANKS_HTML);
}
void handleAdmin() {
  if (checkAuth()) { server.sendHeader("Location", "/dashboard"); server.send(302,"text/plain",""); return; }
  String p = FPSTR(LOGIN_HTML); p.replace("__ERR__", ""); server.send(200, "text/html", p);
}
void handleLogin() {
  if (server.arg("u") == ADMIN_USER && server.arg("p") == ADMIN_PASS) {
    char tok[33]; makeTok(tok); storeSess(tok);
    server.sendHeader("Set-Cookie", String("SID=") + tok + "; Path=/; Max-Age=1800; HttpOnly");
    server.sendHeader("Location", "/dashboard"); server.send(302, "text/plain", "");
  } else {
    String p = FPSTR(LOGIN_HTML); p.replace("__ERR__", "Credenciais invalidas"); server.send(200, "text/html", p);
  }
}
void handleDashboard() { if (!requireAuth()) return; server.send_P(200, "text/html", DASH_HTML); }
void handleLogout() {
  String t = cookieTok(); for (int i=0;i<4;++i) if (t == sessions[i].tok) sessions[i].exp = 0;
  server.sendHeader("Location", "/admin"); server.send(302, "text/plain", "");
}
void handleTime() {
  if (!requireAuth()) return;
  double ms = atof(server.arg("plain").c_str());
  if (ms > 1000000000000.0) {
    clockBaseEpochMs = ms; clockBaseMs = millis(); clockSet = true;
    struct timeval tv; tv.tv_sec = (time_t)(ms/1000.0); tv.tv_usec = 0; settimeofday(&tv, nullptr);
  }
  server.send(200, "text/plain", "ok");
}
void handleNotFound() {                        // qualquer URL desconhecida -> portal
  server.sendHeader("Location", "http://192.168.4.1/"); server.send(302, "text/plain", "");
}

void handleStats() {
  if (!requireAuth()) return;
  uint32_t elapsed = (millis() - lastResetMs) / 1000, total = (uint32_t)RESET_HOURS * 3600UL;
  uint32_t resetIn = elapsed < total ? total - elapsed : 0;
  int active=0, tot=0, con=0;
  for (auto& d : devs) if (d.used) { tot++; if (d.active) active++; if (d.consent) con++; }

  String j; j.reserve(2560); j = "{";
  j += "\"up\":"            + String(millis()) + ",";
  j += "\"resetIn\":"       + String(resetIn) + ",";
  j += "\"clockSet\":"      + String(clockSet ? "true":"false") + ",";
  j += "\"activeDevices\":" + String(active) + ",";
  j += "\"totalDevices\":"  + String(tot) + ",";
  j += "\"totalEvents\":"   + String(ringCount) + ",";
  j += "\"dnsCount\":"      + String(dnsCount) + ",";
  j += "\"bankHits\":"      + String(bankHits) + ",";
  j += "\"consented\":"     + String(con) + ",";
  j += "\"cats\":[";
  for (int c=0;c<NCAT;++c){ if(c) j+=","; j+="{\"n\":\""+String(CAT_NAMES[c])+"\",\"c\":"+String(catCount[c])+"}"; }
  j += "],\"svcs\":[";
  int idx[32]; for (int i=0;i<NSVC;++i) idx[i]=i;      // ordena por contagem (desc)
  for (int a=0;a<NSVC;++a) for (int b=a+1;b<NSVC;++b) if (svcCount[idx[b]]>svcCount[idx[a]]) { int t=idx[a];idx[a]=idx[b];idx[b]=t; }
  int shown=0;
  for (int i=0;i<NSVC && shown<6;++i){ int s=idx[i]; if(!svcCount[s]) continue; if(shown) j+=",";
    j += "{\"n\":\""+String(SVCS[s].name)+"\",\"c\":"+String(svcCount[s])+",\"cat\":\""+String(CAT_NAMES[SVCS[s].cat])+"\"}"; shown++; }
  j += "],\"devices\":[";
  bool f=true;
  for (auto& d : devs){ if(!d.used) continue; if(!f) j+=","; f=false;
    j += "{\"mac\":\""+jesc(d.mac)+"\",\"ip\":\""+jesc(d.ip)+"\",";
    j += "\"first\":"+i64(evEpoch(d.firstMs))+",\"firstRel\":"+String(d.firstMs)+",";
    j += "\"last\":"+i64(evEpoch(d.lastMs))+",\"lastRel\":"+String(d.lastMs)+",";
    j += "\"consent\":"+String(d.consent?"true":"false")+",\"dns\":"+String(d.dns)+",\"active\":"+String(d.active?"true":"false")+"}"; }
  j += "]}";
  server.send(200, "application/json", j);
}

void handleEvents() {
  if (!requireAuth()) return;
  uint32_t n = ringCount < MAX_EVENTS ? ringCount : MAX_EVENTS; if (n > 60) n = 60;
  String j; j.reserve(4096); j = "{\"events\":[";
  bool f = true;
  for (uint32_t i = 0; i < n; ++i) {
    int p = (int)ringHead - 1 - (int)i; p %= MAX_EVENTS; if (p < 0) p += MAX_EVENTS;
    Ev& e = ring[p]; if (!f) j += ","; f = false;
    const char* sn = (e.svc >= 0) ? SVCS[e.svc].name : "";
    j += "{\"t\":"+i64(evEpoch(e.ms))+",\"rel\":"+String(e.ms)+",\"ty\":"+String(e.ty)+",";
    j += "\"mac\":\""+jesc(e.mac)+"\",\"ip\":\""+jesc(e.ip)+"\",\"dom\":\""+jesc(e.dom)+"\",";
    j += "\"svc\":\""+String(sn)+"\",\"cat\":\""+ ((e.ty==2)?String(CAT_NAMES[e.cat]):String("")) +"\",";
    j += "\"bank\":"+String((e.ty==2 && e.cat==C_FIN)?"true":"false")+"}";
  }
  j += "]}";
  server.send(200, "application/json", j);
}

// ------------------------------- Reset 24h ---------------------------------
void clearAll() {
  memset(catCount,0,sizeof catCount); memset(svcCount,0,sizeof svcCount);
  dnsCount = 0; bankHits = 0; ringHead = 0; ringCount = 0;
  for (auto& d : devs) if (d.used) {              // mantem quem esta online, zera o resto
    if (d.active) { char mac[18],ip[16]; strncpy(mac,d.mac,18); strncpy(ip,d.ip,16);
      memset(&d,0,sizeof d); d.used=true; d.active=true; strncpy(d.mac,mac,18); strncpy(d.ip,ip,16);
      d.firstMs=millis(); d.lastMs=millis(); }
    else memset(&d,0,sizeof d);
  }
  Serial.println("[reset] coleta zerada (ciclo de 24h)");
}
void maybeReset() {
  if ((uint32_t)(millis() - lastResetMs) >= (uint32_t)RESET_HOURS * 3600000UL) { clearAll(); lastResetMs = millis(); }
}

// ------------------------------- Setup / Loop ------------------------------
void setup() {
  Serial.begin(115200); delay(200);
  memset(devs,0,sizeof devs); memset(catCount,0,sizeof catCount); memset(svcCount,0,sizeof svcCount);
  memset(sessions,0,sizeof sessions);
  lastResetMs = millis();

  WiFi.onEvent(onWiFiEvent, ARDUINO_EVENT_WIFI_AP_STACONNECTED);
  WiFi.onEvent(onWiFiEvent, ARDUINO_EVENT_WIFI_AP_STADISCONNECTED);
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(apIP, apIP, IPAddress(255,255,255,0));
  WiFi.softAP(AP_SSID, NULL, AP_CHANNEL, 0, AP_MAX_CLIENTS);   // NULL => rede ABERTA
  apNetif = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");

  dnsUdp.begin(53);

  static const char* hdrs[] = { "Cookie" }; server.collectHeaders(hdrs, 1);
  server.on("/",           handleRoot);
  server.on("/consent",    HTTP_POST, handleConsent);
  server.on("/admin",      handleAdmin);
  server.on("/login",      HTTP_POST, handleLogin);
  server.on("/dashboard",  handleDashboard);
  server.on("/logout",     handleLogout);
  server.on("/time",       HTTP_POST, handleTime);
  server.on("/api/stats",  handleStats);
  server.on("/api/events", handleEvents);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.printf("\n[AP] '%s' (aberta) em %s\n", AP_SSID, apIP.toString().c_str());
  Serial.printf("[painel] conecte-se a rede e abra http://%s/admin\n", apIP.toString().c_str());
}

void loop() {
  server.handleClient();
  handleDns();
  uint32_t now = millis();
  if (now - lastLeaseMs > 2000) { lastLeaseMs = now; refreshLeases(); }
  maybeReset();
}

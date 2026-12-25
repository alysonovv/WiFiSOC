#pragma once
// ============================================================================
//  config.h  —  Ajustes do projeto (edite SÓ este arquivo no dia a dia)
// ============================================================================
//  LEIA O README.md ANTES DE LIGAR. Este projeto é uma DEMONSTRAÇÃO EDUCACIONAL
//  de rede fechada, com consentimento. NÃO transmita em local público nem use
//  o nome de um estabelecimento real (isso configura "evil twin" / fraude).
// ============================================================================

// ---- Ponto de acesso aberto (rede da demonstração) -------------------------
// Use um nome claramente de teste. NUNCA imite uma rede/empresa real.
#define AP_SSID         "Monitoramento_DEMO"
#define AP_CHANNEL      6
#define AP_MAX_CLIENTS  8          // nº máx. de dispositivos simultâneos

// ---- Painel administrativo (SOC) -------------------------------------------
// Tráfego é HTTP puro (sem HTTPS) — use uma senha DESCARTÁVEL, nunca uma real.
#define ADMIN_USER      "admin"
#define ADMIN_PASS      "password-here"

// ---- Coleta ----------------------------------------------------------------
#define MAX_EVENTS      300        // eventos recentes mantidos em RAM (anel)
#define MAX_DEVICES     16         // dispositivos rastreados simultaneamente
#define RESET_HOURS     24         // >>> zera TODA a coleta a cada X horas <<<

// Se true, a atividade (consultas DNS / destinos) de um aparelho só é
// registrada DEPOIS que ele toca em "Aceito participar" no portal.
// A conexão/desconexão (MAC + horário) é sempre registrada.
#define CONSENT_REQUIRED true

// ---- Exibição --------------------------------------------------------------
// A formatação de data/hora é feita no navegador do analista (fuso local dele),
// então não há fuso a configurar aqui. O relógio é sincronizado pelo navegador
// no login (mantém o ESP totalmente isolado, sem precisar de internet/NTP).

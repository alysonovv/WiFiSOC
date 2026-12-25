#pragma once
#include <pgmspace.h>
// ============================================================================
//  webpages.h  —  Páginas servidas pelo ESP (portal, login e painel SOC).
//  Sem recursos externos (CDN/fontes): quem abre o painel está ligado ao ESP
//  e NÃO tem internet. Datas/horas são formatadas no navegador do analista.
// ============================================================================

// ------------------------------- PORTAL / CONSENTIMENTO ---------------------
const char CONSENT_HTML[] PROGMEM = R"PG(<!doctype html><html lang=pt-br><head>
<meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<title>Termos de Uso e Politica de Privacidade</title><style>
*{box-sizing:border-box}
body{margin:0;background:#eceff1;color:#202124;
font:14px/1.5 "Segoe UI",Tahoma,Geneva,Verdana,Arial,sans-serif;
display:flex;min-height:100vh;align-items:center;justify-content:center;padding:16px}
.modal{width:100%;max-width:660px;background:#fff;border:1px solid #c6ccd1;border-radius:4px;
box-shadow:0 2px 12px rgba(0,0,0,.18)}
.hd{background:#f5f6f7;border-bottom:1px solid #dadfe3;padding:14px 20px}
.hd h1{margin:0;font-size:16px;font-weight:600;color:#202124}
.hd p{margin:4px 0 0;font-size:12px;color:#5f6368}
.bd{padding:16px 20px}
.lead{font-size:13px;color:#3c4043;margin:0 0 10px}
.terms{height:230px;overflow-y:scroll;border:1px solid #d0d5d9;background:#fafbfc;
padding:10px 14px;font-size:11.5px;line-height:1.55;color:#4a4f54;border-radius:3px}
.terms h2{font-size:11.5px;color:#202124;margin:11px 0 3px;font-weight:700}
.terms h2.first{margin-top:0}
.terms p{margin:0 0 7px}
.chk{display:flex;align-items:flex-start;gap:9px;margin:14px 2px 2px;font-size:13px;color:#202124}
.chk input{margin-top:1px;width:16px;height:16px;flex:none}
.actions{display:flex;justify-content:flex-end;gap:10px;margin-top:16px}
.btn{font-family:inherit;font-size:13px;padding:9px 18px;border-radius:4px;cursor:pointer;border:1px solid;background:#fff}
.decline{color:#5f6368;border-color:#c6ccd1;text-decoration:none;display:inline-block}
.accept{background:#1a73e8;color:#fff;border-color:#1a73e8;font-weight:600}
.accept:disabled{background:#b6c4d6;border-color:#b6c4d6;cursor:not-allowed}
.ft{padding:10px 20px;border-top:1px solid #eceff1;font-size:11px;color:#9aa0a6;text-align:center}
</style></head><body>
<form class=modal method=POST action=/consent>
<div class=hd><h1>Termos de Uso, Politica de Privacidade e Contrato de Licenca de Usuario Final</h1>
<p>Versao 1.0 - Ultima atualizacao: 2025. Leia atentamente antes de prosseguir.</p></div>
<div class=bd>
<p class=lead>Para acessar e utilizar esta rede sem fio, voce deve ler e aceitar integralmente os termos a seguir:</p>
<div class=terms>
<h2 class=first>1. Definicoes</h2>
<p>Para os fins deste instrumento, consideram-se: (i) "Servico", a rede sem fio de demonstracao ora disponibilizada; (ii) "Usuario", a pessoa fisica que a ela se conecta; (iii) "Administrador", o operador responsavel pela rede e pelo painel de monitoramento; (iv) "Dados de Atividade", as informacoes tecnicas geradas pela conexao, conforme a Secao 5.</p>
<h2>2. Objeto e Aceitacao</h2>
<p>O presente contrato regula o acesso e o uso do Servico. Ao marcar a caixa de aceite e/ou prosseguir, o Usuario declara ter lido, compreendido e concordado, de forma livre, expressa e informada, com a totalidade das clausulas aqui previstas, nos termos do art. 7, IX, da Lei n. 12.965/2014 (Marco Civil da Internet) e da Lei n. 13.709/2018 (LGPD).</p>
<h2>3. Natureza Estritamente Educacional</h2>
<p>O Servico constitui uma demonstracao academica de conscientizacao em seguranca da informacao, cuja finalidade e ilustrar os riscos associados a utilizacao de redes sem fio publicas e abertas. Nao se trata de servico de telecomunicacoes, provedor de acesso ou servico comercial de qualquer especie.</p>
<h2>4. Ausencia de Conexao a Internet</h2>
<p>O Usuario reconhece que o Servico NAO fornece acesso a internet. Qualquer tentativa de navegacao resultara em falha de conexao, sendo tal comportamento esperado e inerente a esta demonstracao.</p>
<h2>5. Coleta e Tratamento de Dados de Atividade</h2>
<p>Ao aceitar, o Usuario AUTORIZA EXPRESSAMENTE a coleta, o registro, o tratamento e a exibicao, em painel acessivel ao Administrador, dos seguintes dados gerados por seu dispositivo: (a) o endereco fisico de hardware (MAC); (b) o endereco IP atribuido; (c) os nomes de dominio e destinos consultados pelo dispositivo (consultas DNS); (d) as categorias de servicos e aplicativos inferidas a partir de tais destinos, incluindo, de forma exemplificativa, mensageiros, redes sociais e servicos financeiros; (e) as datas e horarios de conexao, desconexao e de cada atividade registrada.</p>
<h2>6. Finalidade e Base Legal</h2>
<p>O tratamento descrito na Secao 5 tem por unica finalidade a demonstracao educativa prevista na Secao 3, fundamentando-se no consentimento do titular (art. 7, I, da LGPD), o qual podera ser revogado a qualquer momento mediante a desconexao do dispositivo da rede.</p>
<h2>7. Vedacoes de Uso</h2>
<p>E EXPRESSAMENTE VEDADO ao Usuario, durante a demonstracao, utilizar servicos pessoais reais, tais como aplicativos bancarios, carteiras digitais, servicos de pagamento, contas de e-mail ou quaisquer credenciais legitimas. O Usuario e exclusivamente responsavel por eventual descumprimento desta vedacao.</p>
<h2>8. Monitoramento da Rede</h2>
<p>O Usuario esta ciente de que toda a atividade de rede trafegada atraves do Servico podera ser observada e registrada pelo Administrador, para os fins aqui descritos, exatamente como poderia ocorrer em uma rede sem fio publica operada por terceiro mal-intencionado.</p>
<h2>9. Propriedade Intelectual</h2>
<p>Todo o conteudo, codigo-fonte, marcas e materiais relacionados ao Servico permanecem de titularidade exclusiva do Administrador, sendo vedada sua reproducao sem autorizacao previa e por escrito.</p>
<h2>10. Isencao de Garantias</h2>
<p>O Servico e fornecido "no estado em que se encontra" (as is), sem garantias de qualquer natureza, expressas ou implicitas, incluindo, sem limitacao, garantias de disponibilidade, adequacao a finalidade especifica ou ausencia de erros.</p>
<h2>11. Limitacao de Responsabilidade</h2>
<p>Em nenhuma hipotese o Administrador respondera por danos indiretos, incidentais, especiais ou consequentes decorrentes do uso ou da impossibilidade de uso do Servico, ate o limite maximo permitido pela legislacao aplicavel.</p>
<h2>12. Retencao e Eliminacao dos Dados</h2>
<p>Os Dados de Atividade sao mantidos exclusivamente em memoria volatil e eliminados automaticamente a cada ciclo de 24 (vinte e quatro) horas, bem como a qualquer reinicializacao do equipamento, nao havendo armazenamento permanente.</p>
<h2>13. Cookies e Tecnologias Similares</h2>
<p>O painel administrativo podera utilizar cookies estritamente necessarios a autenticacao da sessao do Administrador. O Usuario comum da rede nao e submetido a tais tecnologias.</p>
<h2>14. Alteracoes dos Termos</h2>
<p>O Administrador reserva-se o direito de alterar o presente instrumento a qualquer tempo, passando a nova versao a vigorar a partir de sua disponibilizacao no Servico.</p>
<h2>15. Legislacao Aplicavel e Foro</h2>
<p>Este contrato rege-se pelas leis da Republica Federativa do Brasil, elegendo-se o foro da comarca do Administrador para dirimir eventuais controversias, com renuncia a qualquer outro, por mais privilegiado que seja.</p>
<h2>16. Clausula de Leitura Integral</h2>
<p>Ao marcar a caixa de aceite, o Usuario reconhece que, muito provavelmente, nao leu estes termos ate este ponto - comprovando, na pratica, o proprio objetivo pedagogico desta demonstracao: as pessoas costumam aceitar termos de uso sem le-los.</p>
<h2>17. Disposicoes Gerais</h2>
<p>A eventual invalidade de qualquer clausula nao prejudicara as demais. A tolerancia quanto ao descumprimento de qualquer disposicao nao constituira novacao ou renuncia de direitos.</p>
</div>
<label class=chk><input type=checkbox id=agree required>
<span>Li e concordo com os Termos de Uso, a Politica de Privacidade e o Contrato de Licenca de Usuario Final acima, incluindo a coleta e a exibicao dos meus Dados de Atividade (Secao 5).</span></label>
<div class=actions>
<a class="btn decline" href="/">Recusar</a>
<button class="btn accept" type=submit id=ok>Aceitar e conectar</button></div>
</div>
<div class=ft>&copy; 2025 Rede de Demonstracao Educacional. Todos os direitos reservados.</div>
</form>
<script>
var a=document.getElementById('agree'),o=document.getElementById('ok');
o.disabled=true;a.addEventListener('change',function(){o.disabled=!a.checked;});
</script>
</body></html>)PG";

// ------------------------------- OBRIGADO (pos-consentimento) ---------------
const char THANKS_HTML[] PROGMEM = R"PG(<!doctype html><html lang=pt-br><head>
<meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<title>Acesso autorizado</title><style>
*{box-sizing:border-box}
body{margin:0;background:#eceff1;color:#202124;
font:14px/1.6 "Segoe UI",Tahoma,Geneva,Verdana,Arial,sans-serif;
display:flex;min-height:100vh;align-items:center;justify-content:center;padding:16px}
.modal{width:100%;max-width:520px;background:#fff;border:1px solid #c6ccd1;border-radius:4px;
box-shadow:0 2px 12px rgba(0,0,0,.18)}
.hd{background:#f5f6f7;border-bottom:1px solid #dadfe3;padding:14px 20px}
.hd h1{margin:0;font-size:16px;font-weight:600;color:#188038}
.bd{padding:18px 20px}
.bd p{margin:0 0 10px;color:#3c4043;font-size:13px}
.small{color:#5f6368;font-size:12px}
.ft{padding:10px 20px;border-top:1px solid #eceff1;font-size:11px;color:#9aa0a6;text-align:center}
</style></head><body><div class=modal>
<div class=hd><h1>Acesso autorizado</h1></div>
<div class=bd>
<p>Obrigado. Voce aceitou os Termos de Uso e a Politica de Privacidade (Versao 1.0).</p>
<p class=small>Voce ja pode fechar esta janela.</p>
</div>
<div class=ft>&copy; 2026 Rede de Demonstracao Educacional.</div>
</div></body></html>)PG";

// ------------------------------- LOGIN DO PAINEL ----------------------------
const char LOGIN_HTML[] PROGMEM = R"PG(<!doctype html><html lang=pt-br><head>
<meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<title>SOC // Login</title><style>
:root{--bg:#060a0f;--cy:#27e0d8;--gr:#45f0a6;--rd:#ff4d5e;--tx:#cfe9e3;--dim:#6f8d92}
*{box-sizing:border-box}body{margin:0;background:
radial-gradient(1200px 600px at 50% -10%,rgba(39,224,216,.08),transparent),var(--bg);
color:var(--tx);font:15px/1.5 ui-monospace,Menlo,Consolas,monospace;display:flex;
min-height:100vh;align-items:center;justify-content:center;padding:18px}
.box{width:100%;max-width:360px;border:1px solid #163a40;border-radius:14px;padding:26px;
background:linear-gradient(180deg,#0b131b,#070d12);box-shadow:0 0 40px rgba(39,224,216,.08)}
h1{color:var(--cy);font-size:18px;margin:0 0 2px;letter-spacing:1px}
.sub{color:var(--dim);font-size:12px;margin-bottom:18px}
label{display:block;font-size:11px;color:var(--dim);text-transform:uppercase;margin:12px 0 4px}
input{width:100%;padding:11px;background:#040b0f;border:1px solid #1d4047;border-radius:8px;
color:var(--tx);font-family:inherit;font-size:14px}input:focus{outline:0;border-color:var(--cy)}
button{width:100%;margin-top:18px;padding:12px;border:0;border-radius:9px;cursor:pointer;
background:linear-gradient(90deg,var(--cy),var(--gr));color:#04110f;font-weight:700;font-family:inherit}
.err{color:var(--rd);font-size:12px;margin-top:12px;min-height:14px}
</style></head><body><div class=box>
<h1>&#9650; SOC ACCESS</h1><div class=sub>PUBLIC WI-FI MONITOR &middot; DEMO</div>
<form method=POST action=/login>
<label>Usuario</label><input name=u autocomplete=off autfocus>
<label>Senha</label><input name=p type=password autocomplete=off>
<button type=submit>Entrar</button></form>
<div class=err>__ERR__</div></div></body></html>)PG";

// =================================  PAINEL SOC  =============================
/*DASH_BEGIN*/
const char DASH_HTML[] PROGMEM = R"PG(<!doctype html><html lang=pt-br><head>
<meta charset=utf-8><meta name=viewport content="width=device-width,initial-scale=1">
<title>SOC // Public Wi-Fi Monitor</title><style>
:root{--bg:#05090d;--panel:#0b131b;--panel2:#070f15;--bd:#15303a;--tx:#d4ece7;
--dim:#688488;--cy:#27e0d8;--gr:#45f0a6;--rd:#ff4d5e;--am:#ffcc55;--pu:#9a7bff;--bl:#45a6ff}
*{box-sizing:border-box}html,body{margin:0}
body{background:
linear-gradient(transparent 0 97%,rgba(39,224,216,.035) 100%) 0 0/100% 26px,
radial-gradient(1400px 500px at 80% -15%,rgba(39,224,216,.06),transparent),var(--bg);
color:var(--tx);font:13px/1.45 ui-monospace,SFMono-Regular,Menlo,Consolas,monospace}
.topbar{display:flex;align-items:center;justify-content:space-between;gap:12px;
padding:12px 18px;border-bottom:1px solid var(--bd);position:sticky;top:0;
background:rgba(5,9,13,.92);backdrop-filter:blur(6px);z-index:9;flex-wrap:wrap}
.brand{font-size:15px;letter-spacing:1px;color:var(--cy);font-weight:700}
.brand span{color:var(--dim);font-weight:400}
.brand b{background:var(--gr);color:#04110f;font-size:10px;padding:2px 7px;border-radius:5px;
margin-left:6px;vertical-align:middle}
.status{display:flex;align-items:center;gap:16px;color:var(--dim);font-size:12px;flex-wrap:wrap}
.live{display:flex;align-items:center;gap:6px;color:var(--gr)}
.live i{width:8px;height:8px;border-radius:50%;background:var(--gr);
box-shadow:0 0 8px var(--gr);animation:p 1.2s infinite}
@keyframes p{0%,100%{opacity:1}50%{opacity:.25}}
.logout{color:var(--dim);text-decoration:none;border:1px solid var(--bd);
padding:4px 10px;border-radius:7px}.logout:hover{color:var(--rd);border-color:var(--rd)}
.ribbon{padding:7px 18px;background:rgba(255,204,85,.07);border-bottom:1px solid var(--bd);
color:var(--am);font-size:11.5px;letter-spacing:.3px}
main{padding:16px 18px;max-width:1280px;margin:0 auto}
.kpis{display:grid;grid-template-columns:repeat(6,1fr);gap:12px;margin-bottom:16px}
@media(max-width:900px){.kpis{grid-template-columns:repeat(3,1fr)}}
@media(max-width:520px){.kpis{grid-template-columns:repeat(2,1fr)}}
.kpi{border:1px solid var(--bd);border-radius:12px;padding:13px 14px;
background:linear-gradient(180deg,var(--panel),var(--panel2));position:relative;overflow:hidden}
.kpi::after{content:"";position:absolute;inset:0 0 auto 0;height:2px;background:var(--cy);opacity:.5}
.kpi.bank::after{background:var(--rd)}.kpi.ok::after{background:var(--gr)}
.kpi .l{font-size:10px;text-transform:uppercase;letter-spacing:.8px;color:var(--dim)}
.kpi .v{font-size:27px;font-weight:700;margin-top:6px;color:var(--cy)}
.kpi.bank .v{color:var(--rd)}.kpi.ok .v{color:var(--gr)}
.grid2{display:grid;grid-template-columns:1fr 1fr;gap:14px;margin-bottom:16px}
@media(max-width:860px){.grid2{grid-template-columns:1fr}}
.card{border:1px solid var(--bd);border-radius:12px;padding:14px 16px;
background:linear-gradient(180deg,var(--panel),var(--panel2));margin-bottom:16px}
.card h2{font-size:12px;text-transform:uppercase;letter-spacing:1px;color:var(--tx);
margin:0 0 14px;display:flex;align-items:center;gap:8px}
.card h2 .sub{color:var(--dim);text-transform:none;letter-spacing:0;font-size:11px}
.bar{display:flex;align-items:center;gap:10px;margin:9px 0;font-size:12px}
.bar .n{width:135px;color:var(--dim);white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
.bar .t{flex:1;height:14px;background:#040c10;border-radius:4px;overflow:hidden}
.bar .f{height:100%;border-radius:4px;transition:width .5s}
.bar .c{width:34px;text-align:right;color:var(--tx)}
.donutwrap{display:flex;gap:18px;align-items:center;flex-wrap:wrap}
#donut{width:150px;height:150px;border-radius:50%;flex:none;
background:#040c10;position:relative}
#donut::after{content:"";position:absolute;inset:26px;border-radius:50%;background:var(--panel)}
#legend{list-style:none;margin:0;padding:0;flex:1;min-width:150px}
#legend li{display:flex;align-items:center;gap:8px;margin:5px 0;font-size:12px}
#legend i{width:10px;height:10px;border-radius:3px;flex:none}
#legend b{margin-left:auto;color:var(--tx)}#legend span{color:var(--dim)}
table{width:100%;border-collapse:collapse;font-size:12px}
th{text-align:left;color:var(--dim);text-transform:uppercase;font-size:10px;
letter-spacing:.6px;padding:7px 8px;border-bottom:1px solid var(--bd)}
td{padding:7px 8px;border-bottom:1px solid #0e1f26;white-space:nowrap}
tr:hover td{background:rgba(39,224,216,.04)}
.wrap{overflow-x:auto}.mono{color:var(--dim)}
.pill{padding:2px 8px;border-radius:20px;font-size:10.5px;font-weight:600;
border:1px solid;display:inline-block}
.t-con{color:var(--cy)}.t-dis{color:var(--dim)}.t-ok{color:var(--gr)}.t-dns{color:var(--tx)}
.flag{color:var(--rd);font-weight:700}
.empty{color:var(--dim);padding:18px;text-align:center}
.foot{color:var(--dim);font-size:11px;text-align:center;padding:10px 0 26px}
</style></head><body>
<header class=topbar>
<div class=brand>&#9698; SOC <span>// PUBLIC WI-FI MONITOR</span><b>DEMO</b></div>
<div class=status>
<span class=live><i></i>LIVE</span>
<span>uptime <b id=up>--</b></span>
<span>reset em <b id=rst>--</b></span>
<span id=clk class=mono>relogio: --</span>
<a class=logout href=/logout>sair</a></div>
</header>
<div class=ribbon>&#9888; Ambiente de demonstracao fechado &middot; exibindo apenas atividade de dispositivos que consentiram &middot; uso educacional</div>
<main>
<section class=kpis>
<div class=kpi><div class=l>Dispositivos ativos</div><div class=v id=k_act>0</div></div>
<div class=kpi><div class=l>Dispositivos (total)</div><div class=v id=k_dev>0</div></div>
<div class=kpi><div class=l>Eventos coletados</div><div class=v id=k_ev>0</div></div>
<div class=kpi><div class=l>Consultas DNS</div><div class=v id=k_dns>0</div></div>
<div class="kpi bank"><div class=l>Acessos a bancos</div><div class=v id=k_bank>0</div></div>
<div class="kpi ok"><div class=l>Consentiram</div><div class=v id=k_con>0</div></div>
</section>
<section class=grid2>
<div class=card><h2>Categorias mais acessadas</h2><div id=bars><div class=empty>sem dados ainda</div></div></div>
<div class=card><h2>Servicos (top)</h2><div class=donutwrap>
<div id=donut></div><ul id=legend></ul></div></div>
</section>
<section class=card><h2>Dispositivos na rede</h2>
<div class=wrap><table><thead><tr><th>MAC</th><th>IP</th><th>Visto 1&ordf; vez</th>
<th>Ultima atividade</th><th>Consentiu</th><th>Consultas</th><th>Estado</th></tr></thead>
<tbody id=devt><tr><td colspan=7 class=empty>nenhum dispositivo</td></tr></tbody></table></div></section>
<section class=card><h2>Feed de atividade <span class=sub>(ao vivo)</span></h2>
<div class=wrap><table><thead><tr><th>Horario</th><th>Tipo</th><th>MAC</th><th>IP</th>
<th>Destino</th><th>Servico</th><th>Categoria</th></tr></thead>
<tbody id=evt><tr><td colspan=7 class=empty>aguardando eventos...</td></tr></tbody></table></div></section>
<div class=foot>ESP32-C3 &middot; projeto educacional de conscientizacao sobre redes Wi-Fi publicas</div>
</main>
<script>
const CATCOLORS={"Mensageiros":"#45f0a6","Redes Sociais":"#9a7bff","Servicos Financeiros":"#ff4d5e",
"Streaming":"#ffcc55","Compras":"#45a6ff","Sistema/Nuvem":"#27e0d8","Outros":"#688488"};
const $=id=>document.getElementById(id);
function esc(s){return (s||"").replace(/[&<>"]/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;"}[c]));}
function hhmmss(ms){ms=Math.max(0,ms|0);let s=Math.floor(ms/1000);
return [Math.floor(s/3600),Math.floor(s/60)%60,s%60].map(x=>String(x).padStart(2,"0")).join(":");}
function tfmt(ev){ if(ev.t>0){const d=new Date(ev.t);return d.toLocaleTimeString();}
return "+"+hhmmss(ev.rel); }
function catColor(c){return CATCOLORS_get(c);}
function CATCOLORS_get(c){return CATCOLORS[c]||CATCOLORS["Outros"];}

async function tick(){
 let s,e;
 try{ s=await (await fetch("/api/stats",{cache:"no-store"})).json();
      e=await (await fetch("/api/events",{cache:"no-store"})).json(); }
 catch(err){ return; }
 // KPIs
 $("k_act").textContent=s.activeDevices; $("k_dev").textContent=s.totalDevices;
 $("k_ev").textContent=s.totalEvents;    $("k_dns").textContent=s.dnsCount;
 $("k_bank").textContent=s.bankHits;     $("k_con").textContent=s.consented;
 $("up").textContent=hhmmss(s.up);       $("rst").textContent=hhmmss(s.resetIn*1000);
 $("clk").textContent="relogio: "+(s.clockSet?"sincronizado":"nao sincronizado");
 // barras de categoria
 const maxc=Math.max(1,...s.cats.map(x=>x.c));
 let bh=s.cats.filter(x=>x.c>0);
 $("bars").innerHTML = bh.length? bh.map(x=>`<div class=bar><div class=n>${esc(x.n)}</div>
  <div class=t><div class=f style="width:${Math.round(x.c/maxc*100)}%;background:${CATCOLORS_get(x.n)}"></div></div>
  <div class=c>${x.c}</div></div>`).join("") : '<div class=empty>sem dados ainda</div>';
 // donut de servicos (top)
 const tot=s.svcs.reduce((a,b)=>a+b.c,0);
 if(tot>0){let acc=0,segs=[];for(const v of s.svcs){const p=v.c/tot*100;
   segs.push(`${CATCOLORS_get(v.cat)} ${acc}% ${acc+p}%`);acc+=p;}
   $("donut").style.background=`conic-gradient(${segs.join(",")})`;
   $("legend").innerHTML=s.svcs.map(v=>`<li><i style="background:${CATCOLORS_get(v.cat)}"></i>
     ${esc(v.n)} <span>(${v.cat})</span><b>${v.c}</b></li>`).join("");
 }else{$("donut").style.background="#040c10";$("legend").innerHTML='<li class=empty>sem servicos</li>';}
 // dispositivos
 $("devt").innerHTML = s.devices.length? s.devices.map(d=>`<tr>
   <td>${esc(d.mac)}</td><td class=mono>${esc(d.ip)}</td>
   <td class=mono>${d.first>0?new Date(d.first).toLocaleTimeString():"+"+hhmmss(d.firstRel)}</td>
   <td class=mono>${d.last>0?new Date(d.last).toLocaleTimeString():"+"+hhmmss(d.lastRel)}</td>
   <td>${d.consent?'<span class=t-ok>sim</span>':'<span class=mono>nao</span>'}</td>
   <td>${d.dns}</td>
   <td>${d.active?'<span class=t-con>online</span>':'<span class=t-dis>offline</span>'}</td></tr>`).join("")
   : '<tr><td colspan=7 class=empty>nenhum dispositivo</td></tr>';
 // feed
 const TY={0:["conexao","t-con"],1:["desconexao","t-dis"],2:["DNS","t-dns"],3:["consentiu","t-ok"]};
 $("evt").innerHTML = e.events.length? e.events.map(ev=>{const ty=TY[ev.ty]||["?","t-dns"];
   const dest = ev.dom? esc(ev.dom) : '<span class=mono>-</span>';
   const svc = ev.svc? `<span class=pill style="color:${CATCOLORS_get(ev.cat)};border-color:${CATCOLORS_get(ev.cat)}">${esc(ev.svc)}</span>`:'';
   const cat = ev.cat? (ev.bank?`<span class=flag>${esc(ev.cat)}</span>`:esc(ev.cat)):'<span class=mono>-</span>';
   return `<tr><td class=mono>${tfmt(ev)}</td><td class=${ty[1]}>${ty[0]}</td>
     <td>${esc(ev.mac)||'<span class=mono>-</span>'}</td><td class=mono>${esc(ev.ip)||'-'}</td>
     <td>${dest}</td><td>${svc}</td><td>${cat}</td></tr>`;}).join("")
   : '<tr><td colspan=7 class=empty>aguardando eventos...</td></tr>';
}
// sincroniza o relogio do ESP com o horario deste navegador, depois roda o loop
fetch("/time",{method:"POST",headers:{"Content-Type":"text/plain"},body:String(Date.now())})
 .catch(()=>{}).finally(()=>{tick();setInterval(tick,2000);});
</script></body></html>)PG";
/*DASH_END*/

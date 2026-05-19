
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

const char* AP_SSID  = "APLOGGIN";
const byte  DNS_PORT = 53;
IPAddress   AP_IP(192, 168, 4, 1);
IPAddress   AP_SUBNET(255, 255, 255, 0);

DNSServer dnsServer;
WebServer webServer(80);

// ── HTML DEL PORTAL ─────────────────────────────────
const char PORTAL_HTML[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1">
  <title>Ap Axel · WiFi</title>
  <style>
    @import url('https://fonts.googleapis.com/css2?family=Playfair+Display:wght@400;700&family=Lato:wght@300;400;700&display=swap');

    *, *::before, *::after { margin: 0; padding: 0; box-sizing: border-box; }

    :root {
      --gold:      #c9a96e;
      --gold-light:#e8c98a;
      --gold-dim:  rgba(201,169,110,0.15);
      --dark:      #09090b;
      --card-bg:   rgba(255,255,255,0.04);
      --border:    rgba(201,169,110,0.25);
      --muted:     #6b6b7a;
    }

    html, body {
      height: 100%;
      background: var(--dark);
      font-family: 'Lato', sans-serif;
      color: #e8e8e8;
    }

    body::before {
      content: '';
      position: fixed; inset: 0;
      background:
        radial-gradient(ellipse 80% 60% at 20% 10%, rgba(201,169,110,0.07) 0%, transparent 60%),
        radial-gradient(ellipse 60% 80% at 80% 90%, rgba(30,20,60,0.6) 0%, transparent 70%);
      pointer-events: none;
    }

    .page {
      position: relative;
      min-height: 100vh;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      padding: 24px 16px;
    }

    .card {
      width: 100%;
      max-width: 420px;
      background: var(--card-bg);
      border: 1px solid var(--border);
      border-radius: 20px;
      padding: 48px 40px 40px;
      backdrop-filter: blur(20px);
      box-shadow: 0 32px 64px rgba(0,0,0,0.5), 0 0 80px rgba(201,169,110,0.04);
      animation: fadeUp .6s ease both;
    }

    @keyframes fadeUp {
      from { opacity: 0; transform: translateY(24px); }
      to   { opacity: 1; transform: translateY(0); }
    }

    .logo-area { text-align: center; margin-bottom: 36px; }

    .logo-icon {
      width: 56px; height: 56px;
      margin: 0 auto 16px;
      background: var(--gold-dim);
      border: 1px solid var(--border);
      border-radius: 16px;
      display: flex; align-items: center; justify-content: center;
    }

    .hotel-name {
      font-family: 'Playfair Display', serif;
      font-size: 1.65rem;
      color: var(--gold);
      letter-spacing: 0.5px;
    }

    .hotel-sub {
      font-size: 0.72rem;
      letter-spacing: 3px;
      text-transform: uppercase;
      color: var(--muted);
      margin-top: 6px;
    }

    .divider {
      display: flex; align-items: center; gap: 12px;
      margin-bottom: 28px;
    }
    .divider::before, .divider::after {
      content: ''; flex: 1; height: 1px;
      background: var(--border);
    }
    .divider span {
      font-size: 0.72rem; letter-spacing: 2px;
      text-transform: uppercase; color: var(--muted);
    }

    .form-group { margin-bottom: 18px; }

    label {
      display: block;
      font-size: 0.75rem; letter-spacing: 1.5px;
      text-transform: uppercase; color: var(--muted);
      margin-bottom: 8px;
    }

    input[type="text"], input[type="password"] {
      width: 100%;
      background: rgba(255,255,255,0.05);
      border: 1px solid rgba(255,255,255,0.1);
      border-radius: 10px;
      padding: 14px 16px;
      font-family: 'Lato', sans-serif;
      font-size: 0.95rem;
      color: #fff;
      outline: none;
      transition: border-color .2s, box-shadow .2s, background .2s;
      -webkit-appearance: none;
    }

    input:focus {
      border-color: var(--gold);
      background: rgba(201,169,110,0.06);
      box-shadow: 0 0 0 3px rgba(201,169,110,0.1);
    }

    input::placeholder { color: #3a3a4a; }

    .pass-wrap { position: relative; }
    .pass-wrap input { padding-right: 48px; }
    .eye-btn {
      position: absolute; right: 14px; top: 50%;
      transform: translateY(-50%);
      background: none; border: none; cursor: pointer;
      padding: 4px; color: var(--muted); transition: color .2s;
    }
    .eye-btn:hover { color: var(--gold); }

    .btn-submit {
      width: 100%;
      background: linear-gradient(135deg, #b8924a, #c9a96e, #e8c98a);
      border: none; border-radius: 10px;
      padding: 16px;
      font-family: 'Lato', sans-serif;
      font-size: 0.85rem; font-weight: 700;
      letter-spacing: 2px; text-transform: uppercase;
      color: #0a0800; cursor: pointer;
      transition: transform .15s, box-shadow .15s;
      margin-top: 8px;
      box-shadow: 0 4px 20px rgba(201,169,110,0.25);
    }

    .btn-submit:hover {
      transform: translateY(-2px);
      box-shadow: 0 8px 28px rgba(201,169,110,0.35);
    }

    .btn-submit.loading { pointer-events: none; opacity: 0.7; }

    .pills {
      display: flex; gap: 8px; flex-wrap: wrap;
      justify-content: center; margin-bottom: 28px;
    }
    .pill {
      background: var(--gold-dim);
      border: 1px solid var(--border);
      border-radius: 50px;
      padding: 5px 14px;
      font-size: 0.72rem; color: var(--gold); letter-spacing: 1px;
    }

    .help-text {
      margin-top: 24px; text-align: center;
      font-size: 0.78rem; color: var(--muted); line-height: 1.8;
    }
    .help-text a { color: var(--gold); text-decoration: none; border-bottom: 1px solid rgba(201,169,110,0.3); }

    .footer {
      margin-top: 24px; font-size: 0.7rem;
      color: #2e2e3a; text-align: center; letter-spacing: 1px;
    }

    @media (max-width: 460px) {
      .card { padding: 36px 24px 32px; }
      .hotel-name { font-size: 1.4rem; }
    }
  </style>
</head>
<body>
<div class="page">
  <div class="card">

    <div class="logo-area">
      <div class="logo-icon">
        <svg width="28" height="28" viewBox="0 0 24 24" fill="none"
             stroke="#c9a96e" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round">
          <path d="M1.5 8.5C5.2 4.7 10.3 2.5 12 2.5s6.8 2.2 10.5 6"/>
          <path d="M5 12c1.9-1.9 4.3-3 7-3s5.1 1.1 7 3"/>
          <path d="M8.5 15.5c.9-.9 2.1-1.5 3.5-1.5s2.6.6 3.5 1.5"/>
          <circle cx="12" cy="19" r="1" fill="#c9a96e"/>
        </svg>
      </div>
      <div class="hotel-name">AP</div>
      <div class="hotel-sub">Acceso a Internet &middot; WiFi Premium</div>
    </div>

    <div class="pills">
      <span class="pill"> 10 Mbps</span>
      <span class="pill"> Red Segura</span>
      <span class="pill"> Sin límite</span>
    </div>

    <div class="divider"><span>Iniciar Sesión</span></div>

    <form action="/login" method="POST" onsubmit="handleSubmit()">

      <div class="form-group">
        <label for="username">Usuario / Número de Habitación</label>
        <input type="text" id="username" name="username"
               placeholder="Ej: habitacion101"
               autocomplete="off" autocapitalize="none" spellcheck="false" required>
      </div>

      <div class="form-group">
        <label for="password">Contraseña</label>
        <div class="pass-wrap">
          <input type="password" id="password" name="password"
                 placeholder="••••••••" required>
          <button type="button" class="eye-btn" onclick="togglePass()">
            <svg id="eye-icon" width="18" height="18" viewBox="0 0 24 24"
                 fill="none" stroke="currentColor" stroke-width="2"
                 stroke-linecap="round" stroke-linejoin="round">
              <path d="M1 12S5 5 12 5s11 7 11 7-4 7-11 7S1 12 1 12z"/>
              <circle cx="12" cy="12" r="3"/>
            </svg>
          </button>
        </div>
      </div>

      <button type="submit" class="btn-submit" id="btn">
        Conectar a la Red
      </button>
    </form>

    <div class="help-text">
      ¿Necesitas ayuda? Llama a Recepción al <a href="tel:0">Ext. 0</a><br>
      Al conectarte aceptas nuestra <a href="#">política de uso</a>.
    </div>

  </div>
  <div class="footer">Access Point Axel &nbsp;·&nbsp; TODOS LOS DERECHOS RESERVADOS</div>
</div>

<script>
  function togglePass() {
    const inp = document.getElementById('password');
    const ico = document.getElementById('eye-icon');
    if (inp.type === 'password') {
      inp.type = 'text';
      ico.innerHTML = '<path d="M17.9 17.9C16.2 19.2 14.2 20 12 20 5 20 1 12 1 12a19.8 19.8 0 0 1 5.1-6.9M9.9 4.2C10.6 4.1 11.3 4 12 4c7 0 11 8 11 8a19.5 19.5 0 0 1-2.3 3.6M1 1l22 22" stroke="currentColor" stroke-width="2" fill="none" stroke-linecap="round"/>';
    } else {
      inp.type = 'password';
      ico.innerHTML = '<path d="M1 12S5 5 12 5s11 7 11 7-4 7-11 7S1 12 1 12z"/><circle cx="12" cy="12" r="3"/>';
    }
  }

  function handleSubmit() {
    const btn = document.getElementById('btn');
    btn.textContent = 'Conectando...';
    btn.classList.add('loading');
  }
</script>
</body>
</html>
)=====";

// ── HTML DE BIENVENIDA ───────────────────────────────
const char WELCOME_HTML[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>¡Bienvenido! — Acces Point Axel</title>
  <style>
    @import url('https://fonts.googleapis.com/css2?family=Playfair+Display:wght@400;700&family=Lato:wght@300;400&display=swap');
    *, *::before, *::after { margin:0; padding:0; box-sizing:border-box; }
    body {
      min-height: 100vh;
      display: flex; align-items: center; justify-content: center;
      background: linear-gradient(135deg, #09090b 0%, #1a1a2e 50%, #16213e 100%);
      font-family: 'Lato', sans-serif; color: #e8e8e8;
      padding: 24px 16px;
    }
    .card {
      text-align: center; max-width: 460px; width: 100%;
      background: rgba(255,255,255,0.04);
      border: 1px solid rgba(201,169,110,0.25);
      border-radius: 20px; padding: 56px 40px;
      box-shadow: 0 32px 64px rgba(0,0,0,0.5);
      animation: pop .5s cubic-bezier(.175,.885,.32,1.275) both;
    }
    @keyframes pop {
      from { opacity:0; transform: scale(.9); }
      to   { opacity:1; transform: scale(1); }
    }
    .check {
      width: 72px; height: 72px; margin: 0 auto 24px;
      background: rgba(78,205,141,0.1);
      border: 1px solid rgba(78,205,141,0.3);
      border-radius: 50%;
      display: flex; align-items: center; justify-content: center;
    }
    h1 {
      font-family: 'Playfair Display', serif;
      font-size: 2rem; color: #c9a96e; margin-bottom: 12px;
    }
    p { color: #888; line-height: 1.8; margin-bottom: 32px; font-size: 0.95rem; }
    .badge {
      display: inline-block;
      background: rgba(201,169,110,0.12);
      border: 1px solid rgba(201,169,110,0.35);
      color: #c9a96e; padding: 10px 28px;
      border-radius: 50px; font-size: 0.8rem;
      letter-spacing: 2px; text-transform: uppercase;
    }
    .user-info {
      margin-top: 28px;
      background: rgba(255,255,255,0.03);
      border: 1px solid rgba(255,255,255,0.07);
      border-radius: 12px; overflow: hidden;
    }
    .info-row {
      display: flex; justify-content: space-between;
      padding: 12px 20px; font-size: 0.88rem;
      border-bottom: 1px solid rgba(255,255,255,0.05);
    }
    .info-row:last-child { border-bottom: none; }
    .label { color: #555; }
    .value { color: #ccc; }
    .dot {
      width: 8px; height: 8px; background: #4ecd8d;
      border-radius: 50%; display: inline-block;
      margin-right: 6px; animation: pulse 2s infinite;
    }
    @keyframes pulse { 0%,100%{opacity:1} 50%{opacity:.3} }
  </style>
</head>
<body>
<div class="card">
  <div class="check">
    <svg width="32" height="32" viewBox="0 0 24 24" fill="none"
         stroke="#4ecd8d" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round">
      <polyline points="20 6 9 17 4 12"/>
    </svg>
  </div>
  <h1>¡Bienvenido!</h1>
  <p>
    Tu dispositivo está conectado.<br>
    Ya tienes acceso a la red del hotel.<br>
    Disfruta tu estancia.
  </p>
  <div class="badge">✓ Acceso Concedido</div>

  <div class="user-info">
    <div class="info-row">
      <span class="label">Estado</span>
      <span class="value"><span class="dot"></span>En línea</span>
    </div>
    <div class="info-row">
      <span class="label">Red</span>
      <span class="value">HotelWiFi_Free</span>
    </div>
    <div class="info-row">
      <span class="label">Velocidad</span>
      <span class="value">10 Mbps</span>
    </div>
    <div class="info-row">
      <span class="label">Soporte</span>
      <span class="value">Recepción · Ext. 0</span>
    </div>
  </div>
</div>
</body>
</html>
)=====";

// ─────────────────────────────────────────────────────
//  MANEJADORES HTTP
// ─────────────────────────────────────────────────────

// Redirige todo al portal 
void handleRedirect() {
  webServer.sendHeader("Location", "http://192.168.4.1/portal", true);
  webServer.send(302, "text/plain", "");
}

// Página del portal de login
void handlePortal() {
  webServer.send(200, "text/html", PORTAL_HTML);
}

void handleLogin() {
  String username = webServer.arg("username");
  String password = webServer.arg("password");

  Serial.printf("[LOGIN] Usuario: '%s' | IP: %s\n",
                username.c_str(),
                webServer.client().remoteIP().toString().c_str());

  
  webServer.sendHeader("Location", "http://192.168.4.1/welcome", true);
  webServer.send(302, "text/plain", "");
}

// Página de bienvenida post-login
void handleWelcome() {
  webServer.send(200, "text/html", WELCOME_HTML);
}

// ─────────────────────────────────────────────────────
//  SETUP
// ─────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  Serial.println("\n╔════════════════════════════╗");
  Serial.println("║   PORTAL CAUTIVO ESP32     ║");
  Serial.println("╚════════════════════════════╝\n");

  // Configurar Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(AP_IP, AP_IP, AP_SUBNET);
  WiFi.softAP(AP_SSID);   // Red abierta, sin contraseña

  Serial.printf("✓ AP activo: '%s'\n", AP_SSID);
  Serial.printf("✓ IP: %s\n", AP_IP.toString().c_str());

  // DNS que redirige TODOS los dominios al ESP32
  dnsServer.start(DNS_PORT, "*", AP_IP);
  Serial.println("✓ DNS cautivo activo");

  // Rutas web
  webServer.on("/portal",  HTTP_GET,  handlePortal);
  webServer.on("/login",   HTTP_POST, handleLogin);
  webServer.on("/welcome", HTTP_GET,  handleWelcome);
  webServer.onNotFound(handleRedirect);   // cualquier otra URL → portal

  webServer.begin();
  Serial.println("✓ Servidor HTTP activo en puerto 80");
  Serial.println("\n Conéctate al WiFi: " + String(AP_SSID));
  Serial.println(" Portal: http://192.168.4.1/portal");
  Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
}

// ─────────────────────────────────────────────────────
//  LOOP
// ─────────────────────────────────────────────────────
void loop() {
  dnsServer.processNextRequest();
  webServer.handleClient();
}

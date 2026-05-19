Práctica: Wifi 1 _ESP32

Luis Arturo Cruz Coria
Axel Johab Rodríguez Ortiz

Repositorio de GitHub: https://github.com/arturocruz-0503/Wifi-1-_ESP32 

Video demostrativo: https://youtu.be/1-kkapDc3c8 


Objetivo del proyecto

Realizar un portal cautivo, bajo cualquier temática y para cualquier fin, el cual debe mostrarse tras acceder a la ESP32 en modo AP

•	Habilitar la ESP para emitir una señal WiFi
•	Mostrar una red Wifi (SSID)
•	Mostrar un portal cautivo


Descripción del proyecto

El proyecto consiste en el desarrollo de un portal cautivo utilizando el módulo ESP32, el cual funcionará como un punto de acceso Wi Fi (Access Point o AP) capaz de mostrar una página web antes de permitir cualquier interacción del usuario.

Componentes utilizados
•	Placa ESP32.
•	Jumpers.
•	Equipo con Arduino IDE.

Lógica de funcionamiento del sistema

1. Configuración inicial

Al energizar la ESP32, se inicia la comunicación serial a 115200 baudios. A continuación, se configura el módulo de red en modo Access Point (AP) utilizando la librería WiFi.h, asignándole el SSID definido en la constante AP_SSID ("APLOGGIN") y sin contraseña, lo que lo convierte en una red WiFi abierta a la que cualquier dispositivo cercano puede conectarse.
La dirección IP del punto de acceso se fija manualmente en 192.168.4.1 con una subred 255.255.255.0, garantizando que todos los clientes conectados reciban una IP en el mismo segmento de red.
Paralelamente se inicializan dos servidores sobre ese mismo Access Point: un servidor DNS que escucha en el puerto 53, y un servidor HTTP que escucha en el puerto 80. Ambos trabajarán en conjunto para implementar el comportamiento de portal cautivo.

2. Funcionamiento del portal cautivo

La clave del portal cautivo reside en la combinación del servidor DNS y el servidor HTTP. Al activar el DNS con la instrucción:
dnsServer.start(DNS_PORT, "*", AP_IP);
se le indica que resuelva cualquier nombre de dominio ("*") apuntando a la IP 192.168.4.1. Esto significa que cuando el dispositivo del usuario intente acceder a cualquier sitio web (por ejemplo google.com), el DNS le responderá que esa dirección es 192.168.4.1, forzándolo a aterrizar siempre en el ESP32.
El sistema operativo del teléfono o computadora detecta esta redirección automática y muestra la pantalla de inicio de sesión del portal cautivo sin que el usuario tenga que escribir ninguna URL manualmente.

3. Rutas y manejadores HTTP

El servidor web gestiona cuatro rutas distintas que controlan el flujo de navegación del usuario:
•	GET /portal — Sirve la página HTML del formulario de inicio de sesión (PORTAL_HTML). Es la primera pantalla que ve el usuario al conectarse.
•	POST /login — Recibe las credenciales enviadas por el formulario (usuario y contraseña). En este punto el firmware registra por puerto serial el nombre de usuario y la IP del cliente, y redirige al usuario a la página de bienvenida.
•	GET /welcome — Sirve la página HTML de confirmación (WELCOME_HTML), indicando que el acceso fue concedido y mostrando detalles de la sesión.
•	Cualquier otra URL (onNotFound) — Redirige automáticamente a http://192.168.4.1/portal mediante un código HTTP 302, cerrando así el ciclo del portal cautivo.

4. Página del portal de login (HTML embebido)

El HTML del portal de login está almacenado directamente en la memoria Flash del microcontrolador mediante la macro PROGMEM, evitando consumir la RAM del ESP32. La interfaz visual presenta:
•	Un encabezado con logo de red WiFi y el nombre del punto de acceso ("AP").
•	Tres indicadores en formato píldora que comunican características del servicio: velocidad (10 Mbps), seguridad (Red Segura) y disponibilidad (Sin límite).
•	Un formulario con campo de usuario (número de habitación) y campo de contraseña con opción de mostrar/ocultar el texto mediante un botón de ojo interactivo.
•	Un botón de envío con animación de estado ("Conectando...") que se activa al presionar para dar retroalimentación visual al usuario.
El diseño utiliza un estilo oscuro elegante con tipografía Playfair Display y Lato importadas desde Google Fonts, colores dorados y efectos de desenfoque (backdrop-filter) para lograr una apariencia premium.

5. Página de bienvenida (acceso concedido)

Una vez que el usuario envía el formulario, el servidor lo redirige a /welcome. Esta segunda página confirma visualmente que el acceso fue otorgado. Sus elementos principales son:
•	Un ícono de palomita verde con animación de escala al cargar la página.
•	Texto de bienvenida indicando que el dispositivo ya tiene acceso a la red.
•	Una insignia de color dorado con el texto "Acceso Concedido".
•	Una tabla de información de sesión con estado ("En línea" con punto parpadeante), nombre de red, velocidad y extensión de soporte.

6. Registro de actividad por puerto serial

Cada vez que un usuario intenta iniciar sesión, el firmware imprime en el monitor serial la siguiente información:
[LOGIN] Usuario: 'habitacion101' | IP: 192.168.4.X
Esto permite a quien administre el punto de acceso monitorear en tiempo real los intentos de conexión, identificar qué usuarios se autenticaron y desde qué dirección IP lo hicieron, sin necesidad de ninguna interfaz gráfica adicional.

7. Bucle principal (loop)

El loop del programa ejecuta únicamente dos instrucciones de forma continua:
•	dnsServer.processNextRequest() — Procesa las solicitudes DNS entrantes, respondiendo a cada consulta de dominio con la IP del ESP32.
•	webServer.handleClient() — Atiende las conexiones HTTP de los clientes, ejecutando el manejador correspondiente según la ruta solicitada.
Esta estructura sin bloqueos garantiza que el portal sea capaz de atender múltiples solicitudes de forma eficiente sin interrumpir el flujo de operación.

Para ejecutar

1.Instalar las librerías WiFi.h, WebServer.h y DNSServer.h en el Arduino IDE (incluidas en el paquete ESP32 de Espressif).
2.Conectar la ESP32 por USB a la computadora y seleccionar la placa y puerto COM correctos en el IDE.
3.Compilar y cargar el código. El monitor serial mostrará la IP y el nombre del AP una vez activo.
4.Desde un teléfono o computadora, conectarse a la red WiFi "APLOGGIN" (sin contraseña).
5.El sistema operativo detectará el portal cautivo y abrirá automáticamente la página de login, o se puede acceder manualmente desde http://192.168.4.1/portal.
6.Ingresar cualquier usuario y contraseña; el sistema redirigirá a la página de bienvenida y registrará el intento en el monitor serial.

Comprobar posibles errores
No aparece la pantalla del portal automáticamente:
•	Algunos sistemas operativos tardan unos segundos en detectar el portal cautivo. Si no aparece, abrir manualmente el navegador y escribir http://192.168.4.1/portal.
El ESP32 no crea la red WiFi:
•	Verificar que el paquete de placas ESP32 de Espressif esté instalado correctamente en el Arduino IDE y que la placa seleccionada sea la correcta.
El portal muestra una página en blanco:
•	Asegurarse de que el HTML embebido en PROGMEM no tenga errores de compilación. Revisar que los delimitadores R"=====( ... )=====" estén intactos.
No se ven los intentos de login en el serial:
•	Confirmar que el monitor serial esté configurado a 115200 baudios y que la placa esté conectada correctamente.

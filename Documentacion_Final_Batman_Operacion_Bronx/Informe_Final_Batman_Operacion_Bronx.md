# Batman: Operación Bronx

**Informe técnico final · Versión 7.2**

Proyecto de Alejandro Macias Rodríguez · Informática II · Semestre 2026-2

## 1. Introducción

Batman: Operación Bronx es un videojuego 2D de escritorio desarrollado en C++17 con Qt 6. La historia es ficticia y toma como marco el Bronx de Bogotá en 2016. Batman investiga una red criminal en los callejones, reúne evidencias sobre la ubicación de las personas atrapadas y se dirige a las azoteas para llevarlas a una zona segura. La premisa y los dos escenarios se establecieron en el Momento I (Macias Rodríguez, 2026a).

El juego se dirige a personas interesadas en el sigilo y las plataformas 2D y se juega con teclado. Para Informática II, el proyecto integra programación orientada a objetos, memoria dinámica, simulación física y un agente autónomo. Cada parte se puede seguir desde la entrada del jugador hasta la decisión del modelo y su efecto en pantalla.

La descripción técnica se basa en el ZIP 7.2 publicado. Se auditaron sus 71 archivos, incluidos los 17 encabezados, las 18 fuentes, CMake, los recursos y el binario Linux. Los Momentos I y II documentan la evolución del diseño (alejandro-mr1, 2026).

## 2. Planteamiento del problema

El jugador necesita entender cómo avanzar y por qué fracasa un intento. Durante la infiltración debe interpretar los conos de visión, controlar el ruido y acercarse a las evidencias. Durante el rescate debe prever la trayectoria del salto, soltar el gancho en el momento adecuado y comprobar que los civiles lleguen a la salida. La interfaz comunica ese estado con indicadores, avisos y retroalimentación sonora.

El problema técnico consiste en coordinar la entrada, la simulación y el dibujo. El modelo determina el resultado de cada acción. La ventana recibe las teclas y comunica el resultado. Un paso fijo conecta ambas tareas y permite probar las reglas con independencia del repintado.

## 3. Definición y objetivos

**Objetivo general.** Desarrollar un videojuego 2D funcional que conecte una misión de infiltración con una de rescate, aplicando programación orientada a objetos, modelos físicos y reglas de decisión verificables.

**Objetivos específicos**

- Implementar las condiciones de avance, derrota, victoria y reintento para ambos niveles.
- Construir guardias que patrullen y respondan a la visión y al ruido, con memoria por zonas en uno de ellos.
- Aplicar los modelos oscilatorio, parabólico y pendular y resolver las interacciones con el escenario.
- Separar las reglas del juego del teclado, el renderizado y el audio de Qt.
- Verificar la versión definitiva mediante compilaciones, pruebas de componentes y recorridos completos.

El alcance comprende un juego local de una persona y dos niveles consecutivos. Incluye menú, transición, pantallas de resultado, reintentos, controles de teclado, imágenes y audio. La etapa definitiva emplea una dificultad fija para la infiltración y un tiempo límite de 180 segundos para el rescate.

## 4. Especificación de requerimientos

### 4.1. Requerimientos funcionales

| ID | Requerimiento | Evidencia en la versión 7.2 |
|---|---|---|
| RF-01 | Iniciar una operación, pasar al segundo nivel y mostrar el resultado. | `partida` administra los estados y `ventana` configura los paneles. |
| RF-02 | Reunir tres evidencias y llegar a la salida. La tercera detección produce derrota. | `infiltracion` controla movimiento, evidencias, alerta, protección y salida. |
| RF-03 | Hacer que los guardias reaccionen a lo que ven u oyen. | Los dos guardias patrullan, investigan, persiguen y buscan. Uno registra encuentros por zona. |
| RF-04 | Recorrer los techos con salto y gancho y resolver contactos con los sólidos. | `rescate` integra el salto, consulta anclajes y delega el balanceo a `pendulo`. |
| RF-05 | Llevar a dos civiles a salvo dentro del tiempo disponible. | Los civiles siguen muestras del recorrido de Batman. La victoria exige que ambos estén a salvo y Batman llegue a la salida. |
| RF-06 | Comunicar el estado con gráficos y sonido y permitir reintentar. | `vista` dibuja indicadores, `audio` reproduce sonidos y el reintento reconstruye el nivel. |

### 4.2. Requerimientos no funcionales y restricciones

| Criterio | Decisión comprobable |
|---|---|
| Usabilidad | Las pantallas indican el objetivo inmediato y muestran los controles, avisos y contadores pertinentes. |
| Comportamiento temporal | La simulación avanza en pasos de 1/120 s y la ventana solicita el dibujo por separado. |
| Mantenibilidad | Las clases del modelo usan la biblioteca estándar de C++. Qt se concentra en la entrada principal y la interfaz. |
| Construcción | CMake 3.16 o superior, compilador C++17 y Qt 6.2 o superior con Widgets y Multimedia. |
| Diseño del curso | Se aplican herencia propia, memoria dinámica, excepciones, un agente autónomo, audio y tres modelos físicos. |

La guía de Momento III pide una opción para configurar la dificultad de un nivel. La etapa 7.2 implementa su abstracción mediante `perfil_dificultad` y aplica un solo conjunto de parámetros. El cambio frente al selector anterior está documentado en el commit `48e74d9`. La aceptación de esta diferencia queda en el listado de confirmaciones del Anexo C.

## 5. Metodología y evolución del proyecto

El desarrollo fue incremental e iterativo. Primero se definieron la historia, las metas de cada nivel y los modelos físicos. Después se prepararon los recursos y el diseño del agente. La implementación integró la simulación, la interfaz y el audio. Las refactorizaciones reorganizaron el código y se comprobaron con recorridos y registros comparables.

| Hito | Trabajo y evidencia |
|---|---|
| Momento I | El documento de contexto planteó dos niveles, tres modelos físicos y un agente organizado por componentes. |
| Momento II | Se prepararon sprites y fondos y se presentó un UML de ocho clases. La entrega registra el apoyo de IA en el arte de esa etapa (Macias Rodríguez, 2026b). |
| Implementación del Momento III | Los commits `7ed25a7`, `7f81a6b`, `e77149e` y `34179ea` del repositorio de desarrollo registran la planificación, los niveles y sus físicas, la integración de Qt y audio y el paquete Linux. |
| Organización y alcance | En el repositorio de revisión se separaron las clases por archivos y se estandarizó la sintaxis. El commit `48e74d9` unificó la dificultad y simplificó los controles y opciones. |
| Etapas 6 y 7 | Se reorganizó el almacenamiento de personajes y se hicieron más explícitas las rutas y los cálculos. Después se separaron responsabilidades de la ventana, el dibujo y el inicio del ambiente. |
| Cierre 7.2 | La auditoría 7.1 identificó problemas de robustez. La etapa 7.2 aplicó correcciones en cuatro fases y comparó cada una con la etapa 7. El commit `00cb6e3` contiene el ZIP definitivo. |

### 5.1. Cambios respecto a los Momentos I y II

Se mantuvieron los dos niveles, los tres modelos físicos y el aprendizaje por zonas. El salto alto independiente propuesto en el Momento I quedó fuera de la versión final. El segundo nivel conserva el salto normal con Espacio y el gancho con F. Los contadores por zona usan `std::array<int, 3>` en lugar del `vector<int>` previsto. Los estados de seguimiento y rescate se mantienen en `civil` y el total a salvo se calcula en `rescate`.

El perfil fijo tomó valores intermedios entre las antiguas dificultades normal y experto. Se retiraron los controles duplicados mediante flechas, el interruptor de sonido y el obstáculo asociado con `barrera.png`. La versión final tampoco dispone de botón o pantalla de pausa. El sonido se gobierna mediante el estado de la operación y los techos constituyen los sólidos del rescate.

## 6. Arquitectura del sistema

### 6.1. Organización y comunicación entre capas

El ejecutable `OperacionBronx` comienza en `main.cpp`. Allí se construyen `QApplication` y `ventana`, se muestra el widget principal y se inicia el bucle de eventos. La carpeta `momento 3/` contiene las fuentes del objetivo de CMake. `recursos/` contiene el archivo `.qrc` y sus imágenes y sonidos. `ejecutable/linux-x86_64/` contiene el binario suministrado. El paquete incluye además el plan, el README y diagramas de etapas previas. Las figuras de este informe proceden de los tres UML definitivos aprobados de la etapa 7.2.

La lógica recibe una estructura `entrada`, un intervalo `dt` y un vector de `evento` para registrar sucesos como la recogida de una evidencia. `ventana` convierte las teclas a esa estructura y llama a `partida::actualizar`. `partida` delega en el nivel activo y traduce el `resultado` a una `pantalla`. Después, la ventana envía los eventos acumulados a `audio` y solicita el redibujado. `vista` lee el modelo mediante una referencia constante a `partida`.

### 6.2. Clases y relaciones

| Clases | Responsabilidad y relación |
|---|---|
| `partida` y `nivel` | `partida` dirige el ciclo de la misión y posee el nivel activo. `nivel` es la base abstracta que define la actualización, contiene un `batman` y expone el resultado. |
| `infiltracion` y `rescate` | Heredan de `nivel`. La primera contiene guardias, evidencias y reflectores. La segunda contiene civiles, techos, anclajes y un `pendulo` opcional. |
| `personaje`, `batman`, `guardia` y `civil` | `personaje` concentra posición, velocidad, orientación y traslado. Sus derivados añaden habilidades o estados propios de su papel. |
| `percepcion`, `razonamiento`, `accion` y `aprendizaje` | Se almacenan por valor en cada `guardia`. Separan la detección de estímulos, la elección de conducta, el movimiento y el registro de encuentros. |
| `pendulo` | Mantiene anclaje, longitud, ángulo y velocidad angular. Entrega posición y velocidad tangencial. |
| `ventana`, `vista` y `audio` | `ventana` posee `partida` y `audio`. `vista` es un widget hijo con una referencia de lectura al modelo. `audio` posee cinco objetos `QSoundEffect`. |

La herencia permite tratar los dos niveles como `nivel` y los dos widgets propios como `QWidget`. Las composiciones expresan propiedad, como la de un guardia sobre sus componentes o la de una partida sobre su nivel activo. La asociación entre `vista` y `partida` expresa consulta del modelo. El dibujo depende del nivel concreto para obtener la información de cada escenario.

### 6.3. Bibliotecas y herramientas

CMake selecciona C++17 sin extensiones del compilador y enlaza `Qt6::Widgets` y `Qt6::Multimedia`. Widgets aporta la ventana, los eventos y los controles. El renderizado se realiza con `QPainter`. Multimedia aporta `QSoundEffect`. Entre los tipos de Qt Core se usan `QTimer`, `QElapsedTimer` y `QSet`. El compilador de recursos de Qt integra las imágenes y sonidos registrados en `recursos.qrc` (The Qt Company, s. f.-c, s. f.-d, s. f.-e, s. f.-f, s. f.-g). Los comandos de configuración y compilación están en la Sección 9.2 (Kitware, s. f.).

La lógica emplea la biblioteca estándar para contenedores, funciones matemáticas, algoritmos y memoria. `geometria.h` y `geometria.cpp` definen `punto`, `rectangulo` y sus operaciones. Para compilar puede usarse un kit de Qt Creator o una terminal con CMake y el kit configurados.

### 6.4. Diagramas UML definitivos

La **Figura 1** resume las 13 clases del modelo, la propiedad del nivel activo y la composición del guardia. La **Figura 2** amplía las mismas clases con los atributos, visibilidades y firmas declaradas. La **Figura 3** presenta las relaciones de `ventana`, `vista` y `audio` con el modelo y con Qt.

![Figura 1. Diagrama de clases — Capa lógica resumida.](figuras/01-capa-logica-resumida.png)

*Nota.* UML aprobado de la etapa 7.2. Las cardinalidades distinguen el nivel opcional, las composiciones fijas y los dos personajes de cada grupo.

![Figura 2. Diagrama de clases — Capa lógica completa.](figuras/02-capa-logica-completa.png)

*Nota.* UML aprobado de la etapa 7.2. La lámina ampliada permite consultar los miembros y sus firmas.

![Figura 3. Diagrama de clases — Interfaz gráfica resumida.](figuras/03-interfaz-grafica-resumida.png)

*Nota.* UML aprobado de la etapa 7.2. La vista consulta la partida por referencia y la ventana mantiene su propiedad.

## 7. Desarrollo e implementación

### 7.1. Programación orientada a objetos y gestión de memoria

El encapsulamiento se aprecia en `personaje`. La posición y la velocidad se modifican con `trasladar`, que también ajusta la orientación a partir de la velocidad horizontal. `batman` modifica sus contadores y sus temporizadores con operaciones específicas. `civil` ofrece operaciones para iniciar el seguimiento y marcar la llegada a salvo.

La abstracción central es `nivel::actualizar`. `partida` llama al método virtual y cada nivel aplica sus propias reglas. El destructor virtual permite destruir el nivel concreto mediante un puntero a la base. Las consultas `infiltracion_activa()` y `rescate_activo()` usan `dynamic_cast` y devuelven un puntero constante al tipo solicitado, o un puntero nulo cuando ese tipo no está activo.

Al iniciar o reintentar, `partida` crea el nivel con `std::make_unique`. La asignación del puntero nuevo destruye el nivel anterior. Al volver al menú, `reset()` libera el nivel activo. Batman, guardias y civiles se almacenan por valor en sus propietarios. Los cuatro componentes de cada guardia también son miembros por valor. Así se reserva memoria dinámica para el nivel cuyo tipo cambia durante la partida, y los objetos que comparten su ciclo de vida se destruyen juntos (ISO/IEC JTC 1/SC 22/WG 21, 2017).

En Qt, `vista` y el panel se crean con `ventana` como padre. Los botones y las etiquetas son hijos del panel. Qt libera estos widgets mediante su árbol de objetos. Los cinco `QSoundEffect` se destruyen con el miembro `audio`. La versión 7.2 impide copiar o mover `partida` y rechaza la construcción de `vista` con una partida temporal. Esa decisión protege la referencia de lectura que la vista usa para pintar (The Qt Company, s. f.-a).

### 7.2. Estructuras de datos

| Tipo | Uso y motivo |
|---|---|
| `std::vector` | Almacena paredes, patrullas, rutas, evidencias, reflectores, techos, guardias, civiles y eventos. Facilita recorrer colecciones en orden y construir elementos directamente en ellas. |
| `std::array` | Guarda tres contadores de aprendizaje, los datos de una cuadrícula fija y grupos de sprites de tamaño conocido. |
| `std::queue` | Mantiene la frontera de BFS en orden de llegada al explorar vecinos. |
| `std::deque` | Guarda las muestras del recorrido. Permite agregar al final y retirar las muestras antiguas desde el frente. |
| `std::optional` | Representa objetivos, desvíos, zonas prioritarias, anclajes disponibles y el péndulo activo cuando pueden estar ausentes. |
| `QSet<int>` | Registra teclas sostenidas sin duplicarlas y permite consultar varias direcciones en el mismo paso. |

`evento`, `resultado`, `pantalla` y `conducta` son enumeraciones de ámbito propio. Un `evento::gancho` expresa un hecho de la simulación que la interfaz puede traducir a un sonido. El modelo conserva así su separación de Qt (ISO/IEC JTC 1/SC 22/WG 21, 2017).

### 7.3. Infiltración, sigilo y alerta

La dirección se obtiene restando las teclas opuestas en cada eje. La normalización evita que moverse en diagonal aumente la rapidez. El desplazamiento se comprueba por ejes contra rectángulos ampliados 11 px y los límites de la escena. Si un eje está bloqueado, el otro todavía puede cambiar, lo que permite deslizarse junto a una pared.

La rapidez normal es de 194 px/s. Con Mayús se reduce a 122 px/s y con el modo detective activo, a 96 px/s. Q activa el modo durante 8 s y carga un temporizador de reactivación de 13 s desde la activación. Cuando la rapidez efectiva supera 1 px/s, el desplazamiento produce ruido de intensidad 1,0 en movimiento normal o 0,19 con sigilo o modo detective. Ese ruido puede atraer al guardia al lugar donde percibió a Batman.

E recoge una evidencia a 33 px o menos si hay línea libre. El modo detective resalta las pistas pendientes, como se ve en la Figura 5. La salida se habilita al completar el contador. Los dos reflectores oscilan según `θ(t) = θ₀ + A · sen(t · ω · k + φ)`. `θ₀` es el ángulo central, `A` la amplitud, `ω` la frecuencia angular, `k` el factor del perfil y `φ` la fase. Un reflector ilumina a Batman si lo alcanza dentro del cono y una pared no bloquea el segmento.

El nivel toma el máximo entre el contacto visual normalizado y la exposición normalizada a los reflectores. La barra acota ese resultado a [0, 1]. Un guardia que persigue y se aproxima a menos de 16 px por una línea libre puede elevar la alerta directamente al límite. En las dos primeras detecciones, Batman vuelve al inicio, se cancela el modo detective y los guardias reinician su patrulla. Se conservan las evidencias y se aplica protección durante 1,25 s. La tercera detección produce derrota.

### 7.4. Agente guardia y búsqueda de rutas

**Percepción.** La visión exige alcance, apertura angular y segmento libre. `dentro_de_cono` compara el producto punto de la dirección del guardia con el vector hacia Batman. `linea_libre` recorta el segmento contra los rectángulos de las paredes. La audición exige intensidad positiva y distancia menor que el alcance auditivo multiplicado por la intensidad del ruido.

**Razonamiento.** La prioridad es perseguir si hay visión, investigar si hay ruido, buscar si queda un objetivo o tiempo de búsqueda y patrullar en los demás casos. El guardia guarda la última posición percibida. Si llega sin un estímulo nuevo, puede girar y continuar buscando mientras quede tiempo.

**Acción.** Con un tramo libre, el guardia avanza directamente. Si el tramo está bloqueado, `accion` usa búsqueda en anchura (BFS). Divide el mapa de 960 × 560 px en 60 por 35 celdas de 16 px. Amplía las paredes 9 px para representar el espacio que necesita el guardia. Selecciona las celdas libres más cercanas al origen y al destino y explora los cuatro vecinos ortogonales con `std::queue`. Descarta vecinos bloqueados y tramos que cruzan las paredes ampliadas. Los predecesores permiten reconstruir la ruta. Si no encuentra camino, el guardia permanece en su posición durante ese paso. La ruta se recalcula al vencer la espera de 0,45 s o si el objetivo se aleja más de 36 px del destino anterior. Los puntos intermedios visibles se pueden saltar durante el avance.

**Aprendizaje.** El primer guardia registra un encuentro visual por episodio habilitado. El índice se obtiene de la coordenada horizontal, con cortes en 320 y 640 px. Se descartan valores no finitos y se limita el índice antes de convertirlo a entero. Al terminar un circuito, el guardia puede visitar la zona con más encuentros. En caso de empate se conserva la primera zona. La memoria se conserva al reiniciar la patrulla tras una detección y se pierde cuando se reconstruye el nivel. El segundo guardia sigue su circuito sin incorporar desvíos aprendidos.

| Parámetro del perfil fijo | Valor |
|---|---|
| Alcance visual y semiapertura de los guardias | 115,5 px y 30,5° |
| Alcance auditivo base | 123 px |
| Rapidez de patrulla y persecución | 68 y 136 px/s |
| Duración de la búsqueda | 2,625 s |
| Factor de rapidez de los reflectores | 1,12 |
| Exposición al reflector y contacto visual para llenar la alerta | 0,93 s y 0,99 s |

### 7.5. Rescate, modelo parabólico y colisiones

En rescate, A y D producen movimiento horizontal con rapidez base de 238 px/s. Al pulsar Espacio desde el suelo, la velocidad vertical inicial es −318 px/s. El eje vertical crece hacia abajo y la gravedad es 790 px/s². En cada paso de movimiento libre se actualiza la posición con `x′ = x + vₓ · dt` y `y′ = y + vᵧ · dt + ½ · g · dt²`. La velocidad vertical pasa a `vᵧ′ = vᵧ + g · dt`. Durante el salto se conserva la velocidad horizontal adquirida, con la posibilidad de iniciarla si es prácticamente nula.

Los cinco techos se representan como rectángulos. Con un margen lateral de 11 px, `resolver_contacto_con_techo` comprueba si Batman cruza la cara superior mientras baja o si alcanza un costado. En el primer caso fija la altura y pone en cero la velocidad vertical. En el segundo corrige la posición horizontal y anula esa componente de la velocidad. Si Batman cae por debajo de `y = 620`, reaparece en el punto de control, el historial se limpia y los civiles que lo seguían se reposicionan. El reloj continúa descendiendo.

### 7.6. Gancho pendular y seguimiento de civiles

F usa un anclaje si está a una distancia de 170 a 330 px y cumple los límites de altura y separación horizontal. Desde el suelo, inicia un impulso y vuelve a intentar el enganche tras una preparación de 0,24 s. `pendulo` toma la distancia inicial como longitud y proyecta la velocidad sobre la tangente. Si la magnitud de la velocidad angular queda por debajo de 1,35 rad/s, aplica ese mínimo con la orientación de entrada.

La aceleración angular es `−(g/L) · sen(θ)`. Primero se actualiza la velocidad angular y luego el ángulo. La posición se obtiene con `x = xₐ + L · sen(θ)` y `y = yₐ + L · cos(θ)`. Una segunda pulsación de F elimina el péndulo y el movimiento libre retoma la velocidad tangencial de salida. El contacto con un techo también puede terminar el balanceo. La Figura 6 muestra el gancho activo.

Con E y a menos de 56 px de un civil disponible, este empieza a seguir al jugador. El nivel guarda muestras de tiempo y posición en un `std::deque` y retira las antiguas. `std::lower_bound` busca la primera muestra cuyo tiempo sea mayor o igual al instante solicitado, con un retraso de 0,36 s para el primer civil y 0,65 s para el segundo. Cada uno avanza hacia esa muestra hasta un máximo de `565 · dt` píxeles por paso. El civil queda a salvo cuando entra en el rectángulo seguro y deja de seguir. La victoria exige que estén a salvo los dos civiles y Batman esté en la zona. Al agotarse los 180 s, ocurre la derrota (ISO/IEC JTC 1/SC 22/WG 21, 2017).

### 7.7. Interfaz, temporización, recursos y audio

El panel cambia su texto y botones según la pantalla. `ventana` registra las direcciones y el sigilo como teclas sostenidas y consume E, Q, Espacio y F como pulsaciones de un paso. Ignora la autorrepetición del sistema durante el juego y limpia las entradas cuando la ventana pierde actividad.

Un `QTimer` preciso solicita actualizaciones cada 16 ms. `QElapsedTimer` mide el intervalo real y la ventana incorpora hasta 0,20 s por llamada al acumulador. Mientras queda tiempo acumulado y la pantalla sigue en juego, consume pasos de 1/120 s. Así, el número de pasos por repintado puede variar y el intervalo de integración se mantiene fijo (The Qt Company, s. f.-b, s. f.-e).

`vista::paintEvent` crea un `QPainter` y adapta la escena lógica de 960 × 560 px al área real sin cambiar su proporción. En rescate desplaza la cámara en horizontal. El fondo se desplaza más lentamente y los indicadores se dibujan en coordenadas de pantalla. En infiltración, el dibujo de los conos aproxima el alcance mediante rayos recortados contra las paredes. La decisión de detección se calcula en la lógica con la distancia, el ángulo y la línea libre (The Qt Company, s. f.-c).

El archivo `.qrc` reúne 19 PNG, dos JPG y cinco WAV bajo el prefijo `/juego`. CMake activa `AUTORCC`. Las imágenes se cargan con `QPixmap` y el README atribuye los recortes al material del Momento II. `ambiente.wav` se repite mientras se juega la infiltración. `confirmar.wav`, `alerta.wav`, `rescate.wav` y `gancho.wav` corresponden a eventos del modelo. La señal `statusChanged` permite iniciar el ambiente cuando termina de cargar si su reproducción sigue activa. El propio `QSoundEffect` es el contexto de esa conexión (The Qt Company, s. f.-d, s. f.-g).

### 7.8. Validación de entradas y excepciones

El constructor de `guardia` rechaza una patrulla vacía. Los constructores de `rescate` y `pendulo` validan parámetros físicos con `std::invalid_argument`. La carga de un recurso gráfico inválido produce `std::runtime_error`. En el arranque, `main` comunica las excepciones que captura mediante `QMessageBox`. Las entradas de simulación de la etapa 7.2 ignoran los intervalos no finitos o no positivos antes de modificar el estado.

## 8. Procedimientos de prueba

### 8.1. Método y entorno

La fase final se comprobó con GCC 14.2 y Qt 6.8.2 en Debian 13 de 64 bits. Se compilaron configuraciones Release y Debug. Se activaron las advertencias `-Wall -Wextra -Wpedantic` y se ejecutaron comprobaciones de Debug con AddressSanitizer y UndefinedBehaviorSanitizer, incluidas conversiones y divisiones. Los guiones automatizados se conservaron en el entorno de verificación. Se ejecutaron contra la etapa 7.2 y se compararon con los registros de la etapa 7 en condiciones reproducibles. El Anexo B identifica los registros que respaldan la tabla.

| Prueba | Procedimiento | Resultado esperado | Resultado obtenido |
|---|---|---|---|
| Compilación y arranque | Configurar CMake en Release y Debug y ejecutar el binario Linux. | Compilar y abrir el menú. | Ambas configuraciones compilaron. El ejecutable extraído del ZIP arrancó. |
| Menú y teclado | Enviar eventos de teclado y pulsaciones de botones. Cambiar el foco y el tamaño de ventana. | Actualizar controles y limpiar la entrada al perder el foco. Mantener la escena proporcionada. | Pasaron las aserciones de botones, teclas simultáneas, autorrepetición y foco. |
| Infiltración | Completar una ruta de entradas reproducible, recoger las tres pistas y llegar a la salida. | Activar habilidades, registrar las evidencias y mostrar la transición. | El recorrido terminó con tres evidencias y la pantalla «Las azoteas». |
| Guardias y BFS | Ejercitar visión, audición, búsqueda, rutas empatadas y sin salida, y patrullar después de aprender una zona. | Preservar prioridades, rutas y el desvío aprendido. | Los 640 estados de la patrulla con desvío coincidieron con la referencia. Pasaron los casos de percepción y rutas. |
| Geometría y colisiones | Comparar puntos, segmentos, márgenes y conos. Ejecutar el recorrido lateral y el ensayo de patrulla prolongado. | Producir intersecciones y contactos consistentes. | Coincidieron los 110 registros de geometría. En 63 973 pasos del ensayo de patrulla no se registró un guardia dentro o sobre el límite de una pared. |
| Físicas y gancho | Verificar oscilación, salto y velocidad tangencial. Usar el gancho y soltar en el recorrido de rescate. | Cambiar la orientación del haz, conservar la longitud del péndulo y poder continuar tras soltarlo. | Pasaron las aserciones de los tres modelos y se completaron los balanceos del recorrido. |
| Seguimiento y rescate | Activar a los dos civiles y llevarlos a la zona segura. Probar dos muestras con el mismo tiempo. | Elegir la primera muestra válida y registrar la llegada de los dos civiles. | Se mantuvo el desempate por primera muestra. Ambos civiles llegaron a salvo. |
| Transición y resultados | Usar la actualización real de `ventana` para avanzar y forzar las condiciones de victoria y derrota. | Mostrar los paneles correctos al completar la infiltración, ganar o perder. | Se verificaron la transición, la victoria, la derrota por detecciones y la derrota por tiempo. |
| Reintento y ciclo de vida | Reintentar tras perder y repetir la creación, el reinicio y la destrucción del nivel. | Reconstruir el nivel y restaurar sus contadores. | Pasaron los recorridos de reintento y 350 ciclos del ensayo de modelo. |
| Temporizadores | Contrastar el tiempo de rescate, el foco y el límite del acumulador. | Consumir pasos de 1/120 s y finalizar al llegar a cero. | Se verificaron el intervalo fijo, el límite de 0,20 s por actualización y la derrota por tiempo. |
| Audio | Capturar los cinco sonidos en una salida virtual y probar activación y cancelación durante la carga. | Reproducir los efectos y respetar el estado del ambiente. | Los cinco picos registrados coincidieron con la referencia. Pasaron los casos de carga y cancelación. |
| Robustez de la API | Probar entradas inválidas y compilar casos que intentan copiar o mover `partida` o construir `vista` con una partida temporal. | Rechazar usos fuera del contrato sin alterar los estados válidos. | Cinco valores inválidos de `dt` se ignoraron en siete entradas públicas. Se rechazaron 18 combinaciones de parámetros no finitos y seis usos incorrectos al compilar. |
| Equivalencia visual y lógica | Ejecutar las cuatro fases y comparar con la etapa 7 seis registros y 36 capturas por fase. | Conservar las salidas de los escenarios cubiertos. | Coincidieron los seis registros y las 36 imágenes, incluidas las verificaciones de Debug con sanitizadores. |

### 8.2. Validación manual y alcance

El autor informó que pudo ejecutar el videojuego y comprobó que la jugabilidad se mantuvo después de la refactorización. Esa observación se registra como validación manual del funcionamiento general. Las cifras de la tabla corresponden a guiones y registros automatizados.

Las pruebas gráficas automatizadas usaron el modo *offscreen* de Qt y la prueba de sonido usó una salida virtual. Los recorridos cubren condiciones concretas, de modo que sus resultados permiten comparar versiones bajo esas condiciones. La salida virtual comprueba la reproducción y el pico de amplitud, mientras que la latencia y la experiencia en un dispositivo físico quedaron fuera de esa medición. Las capturas del Anexo A se obtuvieron al recompilar el código 7.2 del ZIP y ejecutar el recorrido con Qt. Sus huellas coincidieron con el registro final.

## 9. Guía de instalación y uso

### 9.1. Requisitos

- Equipo de escritorio con teclado, pantalla y salida de audio para escuchar el juego. La ventana tiene un tamaño mínimo configurado de 800 × 480 px. Esa medida corresponde a la interfaz y no a un requisito medido de hardware.
- Compilador con soporte C++17, CMake 3.16 o superior y un kit de Qt 6.2 o superior con Qt Widgets y Qt Multimedia.
- Para el binario suministrado, Debian 13 de 64 bits y las bibliotecas de ejecución de Qt y sus complementos gráficos. El README indica `libqt6widgets6`, `libqt6multimedia6` y `qt6-qpa-plugins`.
- Qt Creator es una opción de desarrollo. Puede usarse una terminal con el compilador y el kit configurados.

### 9.2. Compilar y ejecutar

Obtenga el archivo `Operacion-Bronx-Momento-III-Etapa-7.2.zip` y extráigalo. El proyecto se configura desde `momento 3/`. [Paquete de la etapa 7.2](https://github.com/alejandro-mr1/prueba/raw/00cb6e30271d2639465e2186f5601343793b428f/Operacion-Bronx-Momento-III-Etapa-7.2.zip)

En Qt Creator, abra `momento 3/CMakeLists.txt`, elija un kit de escritorio con Widgets y Multimedia, configure el proyecto y pulse **Ejecutar**. En una terminal, sitúese en la carpeta extraída `momento 3` y use los comandos del README (Kitware, s. f.).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

En Linux, con un generador de configuración única, ejecute `./build/OperacionBronx`. En Debian 13 también puede iniciar el binario incluido con `./ejecutable/linux-x86_64/OperacionBronx`. Si el archivo perdió su permiso ejecutable durante la extracción, restáurelo con `chmod +x ./ejecutable/linux-x86_64/OperacionBronx`.

| Síntoma | Comprobación |
|---|---|
| CMake no encuentra Qt6. | Revise que el kit incluya Widgets y Multimedia. Para indicarle la instalación, repita la configuración con `-DCMAKE_PREFIX_PATH="/ruta/al/kit/Qt"`. |
| El binario no arranca por bibliotecas o un complemento de plataforma. | Compruebe las bibliotecas de ejecución y los complementos del mismo kit de Qt. Si el sistema difiere de Debian 13, compile con el kit de ese equipo. |
| Falta audio. | Revise la salida del sistema y el componente Qt Multimedia. Los WAV ya están incluidos como recursos de la aplicación. |
| Se empaqueta una compilación de Windows. | Use el `windeployqt` del mismo kit para copiar las DLL y complementos junto al ejecutable producido. La ruta del ejecutable depende del generador de CMake (The Qt Company, s. f.-h). |

### 9.3. Guía del jugador

1. En el menú, pulse **Iniciar operación**. La Figura 4 muestra esa pantalla.
2. En infiltración, muévase con **WASD**. Mantenga **Mayús** para reducir la rapidez y el ruido. Pulse **Q** para revelar pistas durante ocho segundos. Use **E** cerca de una evidencia para recogerla. Busque las tres y llegue a la salida antes de la tercera detección.
3. Pulse **Iniciar rescate** al terminar el primer nivel. Use **A** y **D** para desplazarse y **Espacio** para saltar. Pulse **F** cuando el anclaje esté disponible. Cuando avance hacia el siguiente techo, vuelva a pulsar **F** para soltarse.
4. En rescate, use **E** cerca de cada civil y conduzca a ambos hasta la zona segura. Batman también debe entrar en ella. El límite es de tres minutos. Una caída permite reaparecer en el punto de control mientras quede tiempo.
5. Si pierde, utilice **Reintentar nivel** o vuelva al menú. Al completar el rescate, la pantalla de victoria ofrece **Volver al menú**.

## 10. Resultados y discusión

La versión 7.2 ofrece un recorrido completo del menú a la victoria. El primer nivel combina información visual, ruido y decisiones del agente. El segundo usa movimiento parabólico, balanceo y seguimiento para resolver una misión con tiempo límite. Los resultados de la Sección 8 respaldan que las correcciones finales conservaron el comportamiento de los recorridos comparados.

Una dificultad del desarrollo fue coordinar los contactos físicos con la cámara, las animaciones y el sonido. Separar esas responsabilidades permitió corregir la detección de tramos y la búsqueda de rutas en el modelo sin convertir la lógica en código de dibujo. La interfaz consume el resultado de la simulación y los eventos generados en cada actualización.

Las simplificaciones de la versión final tienen efectos concretos en la lectura del código. Las nueve asignaciones de `crear_perfil()` muestran qué regula cada parámetro. El comparador `muestra_anterior_a` da nombre a la condición de búsqueda del historial. `resolver_contacto_con_techo` expresa que se consideran tanto aterrizajes como impactos laterales. Las validaciones eliminan varios estados inválidos al entrar en la simulación y preservan el paso fijo del juego.

Entre las limitaciones verificadas están el entorno de prueba Linux y la falta de mediciones de rendimiento o latencia de audio en hardware físico. En una prueba aislada de la API, el menor `double` positivo produjo `NaN` al obtener la velocidad mediante el recíproco de `dt`, tanto en la etapa 7 como en 7.2. La ventana usa 1/120 s, y esa condición extrema no apareció durante el juego. El perfil fijo, el único salto y los controles definidos por nivel corresponden al alcance elegido. La diferencia frente al selector solicitado en la guía se documenta por separado.

Como mejoras futuras, sería útil incluir un objetivo de pruebas en CMake para ejecutar los casos al clonar el proyecto, validar el despliegue en otros sistemas y definir explícitamente el intervalo admisible de `dt` para usos del modelo fuera de la ventana. Estas propuestas corresponden a trabajo posterior.

## 11. Conclusiones

- Se obtuvo un videojuego funcional con dos niveles conectados, reglas de victoria y derrota y tres modelos físicos con funciones distintas en la partida.
- La herencia compartió el estado de los personajes, mientras que el polimorfismo permitió que `partida` avanzara cualquiera de los dos niveles con la misma interfaz. La composición mantuvo juntos los componentes de cada guardia y los objetos que pertenecen al nivel.
- El ciclo de vida del nivel activo quedó expresado mediante `std::unique_ptr`. Los objetos almacenados por valor y los padres de Qt redujeron la necesidad de administrar liberaciones manuales.
- La separación entre lógica y Qt permitió contrastar las posiciones, las decisiones, el dibujo y el sonido por separado. Las pruebas de equivalencia hicieron posible simplificar el código y verificar que ambos recorridos seguían funcionando.
- La etapa 7.2 cerró los cambios de robustez y legibilidad que tenían evidencia en la auditoría. El resultado puede explicarse con los UML, los recorridos y los casos límite identificados en el informe.

## 12. Referencias bibliográficas

alejandro-mr1. (2026). *Batman: Operación Bronx, Momento III, etapa 7.2* [Código fuente y ejecutable]. GitHub. [ZIP del commit 00cb6e3](https://github.com/alejandro-mr1/prueba/raw/00cb6e30271d2639465e2186f5601343793b428f/Operacion-Bronx-Momento-III-Etapa-7.2.zip)

ISO/IEC JTC 1/SC 22/WG 21. (2017). *Working draft, standard for programming language C++* (N4659). [Documento de WG21](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/n4659.pdf)

Kitware. (s. f.). *cmake(1)*. CMake 3.16 Documentation. [Manual de CMake](https://cmake.org/cmake/help/v3.16/manual/cmake.1.html)

Macias Rodríguez, A. (2026a). *Extensión del contexto — Proyecto final: Batman* [Entrega del Momento I]. GitHub. [Documento del Momento I](https://github.com/alejandromaciasr-bot/proyecto-final/blob/main/momento%201/EXTENSION%20CONTEXTO.pdf)

Macias Rodríguez, A. (2026b). *Momento 2 — Proyecto final: Batman: Operación Bronx* [Entrega de Informática II]. GitHub. [Documento del Momento II](https://github.com/alejandromaciasr-bot/proyecto-final/blob/main/momento%202/MOMENTO%202.pdf)

*Momento III. Implementación y entrega final*. (s. f.). [Guía de la asignatura Informática II facilitada para el proyecto].

The Qt Company. (s. f.-a). *Object Trees & Ownership*. Qt 6. [Documentación oficial](https://doc.qt.io/qt-6/objecttrees.html)

The Qt Company. (s. f.-b). *QElapsedTimer Class*. Qt 6. [Documentación oficial](https://doc.qt.io/qt-6/qelapsedtimer.html)

The Qt Company. (s. f.-c). *QPainter Class*. Qt 6. [Documentación oficial](https://doc.qt.io/qt-6/qpainter.html)

The Qt Company. (s. f.-d). *QSoundEffect Class*. Qt 6. [Documentación oficial](https://doc.qt.io/qt-6/qsoundeffect.html)

The Qt Company. (s. f.-e). *QTimer Class*. Qt 6. [Documentación oficial](https://doc.qt.io/qt-6/qtimer.html)

The Qt Company. (s. f.-f). *Qt Widgets*. Qt 6. [Documentación oficial](https://doc.qt.io/qt-6/qtwidgets-index.html)

The Qt Company. (s. f.-g). *The Qt Resource System*. Qt 6. [Documentación oficial](https://doc.qt.io/qt-6/resources.html)

The Qt Company. (s. f.-h). *Qt for Windows — Deployment*. Qt 6. [Documentación oficial](https://doc.qt.io/qt-6/windows-deployment.html)

## 13. Anexos

### Anexo A. Capturas de la versión 7.2

Las Figuras 4 a 7 muestran el menú, la infiltración con el modo detective, el balanceo y el resultado final de un recorrido reproducido con la aplicación Qt. Los tres diagramas UML definitivos se integraron como Figuras 1 a 3 en la Sección 6.4. La guía de usuario está en la Sección 9.3.

![Figura 4. Menú de inicio.](figuras/04-menu.png)

![Figura 5. Infiltración con el modo detective activo.](figuras/05-infiltracion-detective.png)

![Figura 6. Balanceo del gancho en el segundo nivel.](figuras/06-rescate-balanceo.png)

![Figura 7. Victoria después de llevar a ambos civiles a salvo.](figuras/07-victoria.png)

### Anexo B. Trazabilidad de la verificación

Los registros y guiones enumerados en esta tabla proceden de la carpeta de verificación de la etapa 7.2. La carpeta de pruebas se mantuvo fuera del ZIP del juego. El archivo distribuido se identifica por el commit `00cb6e3` y su SHA-256 es `4c2d99cebee16a1c41f637035929fd329e273ee0a37232f7fd8591cd4059f776`.

| Evidencia | Qué permite comprobar |
|---|---|
| `build-fase-4.log` y `build-debug.log` | Compilación de Release y Debug del cierre 7.2. |
| `fase-4.log`, `modelo-fase-4/` y `modelo-debug/` | Comparación de seis registros de lógica y verificación instrumentada. |
| `gui-fase-4.log`, `gui-debug.log` y `transiciones-fase-4.log` | Comparación visual, controles y transición, victoria y derrotas desde la ventana. |
| `patrulla-fase-4.log`, `muestras-actual.log` y `estres.log` | Desvío de patrulla, selección de la primera muestra y recorrido prolongado del agente. |
| `robustez-final.log` y `compilacion-*.log` | Pruebas de intervalos, parámetros, aprendizaje y usos rechazados por el compilador. |
| `audio-final.log` e `inicio-final.log` | Reproducción en salida virtual y arranque del ejecutable. |

El siguiente fragmento de `rescate.cpp` muestra la búsqueda que selecciona la muestra de seguimiento de un civil. El historial se recorre mediante iteradores constantes y un comparador que determina si la muestra queda antes del tiempo buscado.

```cpp
const double instante_buscado = tiempo - retraso;
const auto muestra_retrasada =
    std::lower_bound(m_recorrido.cbegin(), m_recorrido.cend(),
                     instante_buscado, muestra_anterior_a);
```

### Anexo C. Información por confirmar

- **[PENDIENTE DE CONFIRMAR]** Aceptación docente del perfil fijo frente al requerimiento de un selector de dificultad.
- **[PENDIENTE DE CONFIRMAR]** Fecha, plataforma y detalles del recorrido validado manualmente por el autor, si se requiere formalizar esa evidencia.
- **[PENDIENTE DE CONFIRMAR]** Requisitos mínimos de hardware medidos y pruebas de ejecución en Windows o macOS, si forman parte de la entrega.
- **[PENDIENTE DE CONFIRMAR]** Enlaces definitivos del tráiler y del video de sustentación exigidos por la guía del curso.

La guía de la asignatura pide un informe de elaboración propia. Este documento reúne el material técnico y la evidencia para la revisión y redacción final del autor.

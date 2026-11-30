# Proyecto Mecatrónica ME4250 - CreeperBot

<p align="center">
  <img width="300" alt="Render CAD Creeper" src="./Multimedia/render_cad.png" />
  <img width="300" alt="Prototipo Final Creeper" src="./Multimedia/robot_final.jpg" />
</p>

## Integrantes
- Ivan Garrido
- Camila Alfaro
- M. Celeste Zarate
- Ignacio Torres

## Equipo Docente
- **Profesor:** Harold Valenzuela
- **Auxiliares:** Emilia Gutiérrez y Benjamín Bou
- **Ayudantes:** Fernanda Echeverría, Joaquín Zúñiga y Hernan Reyes.



---

# Índice de contenidos
- [Descripción](#descripción)
- [Objetivos](#objetivos)
- [Listado de materiales](#listado-de-materiales)
- [Diseño](#diseño)
- [Electrónica](#electrónica)
- [Software y lógica](#software-y-lógica)
- [Archivos CAD](./CADs/)
- [Multimedia](./Multimedia/)

---

# Descripción
El presente repositorio contiene la documentación, códigos fuente y modelos CAD correspondientes al desarrollo del robot autobalancín con temática de **Creeper (Minecraft)**.

El prototipo opera como un péndulo invertido sobre dos ruedas capaz de mantener su equilibrio vertical de forma autónoma frente a perturbaciones externas. La propuesta estética reinterpreta la geometría prismática y pixelada del personaje mediante un diseño modelado en **Fusion 360**, combinando una estructura resistente con una distribución interna por niveles que optimiza la posición del centro de masa y facilita el montaje del cableado.

El sistema es controlado por un microcontrolador **Arduino UNO**, el cual procesa en tiempo real la inclinación medida por un sensor inercial (**MPU-9265**). A través de un algoritmo de control **PID** implementado en C++, el controlador regula el sentido y la velocidad de los motores DC mediante un puente H **L298N**, demostrando la aplicación práctica de dinámica de cuerpos rígidos y control en lazo cerrado.

**Características principales:**
- **Modelado CAD:** Diseño paramétrico en Fusion 360 integrando chasis interno y carcasa exterior.
- **Fabricación:** Combinación de corte láser en MDF para la estructura y pisos internos, impresión 3D para componentes específicos y detalles estéticos, y carcasa fabricada en cartón
- **Electrónica:** Integración de Arduino UNO, IMU (MPU-9265), driver L298N y motorreductores DC.
- **Control:** Estabilización en tiempo real mediante filtro complementario y lazo PID.

---

# Objetivos
El objetivo principal de este proyecto es diseñar, fabricar e integrar un robot autobalancín funcional inspirado en la estética de un Creeper, implementando un controlador PID capaz de estabilizar el sistema de forma autónoma compensando la inercia de su estructura vertical.

Para cumplir con esto, el proyecto aborda:
1. **Integración electromecánica:** Conectar y alimentar de forma confiable el Arduino UNO, el sensor inercial, el puente H L298N y los motores DC.
2. **Diseño estructural y estético:** Desarrollar un chasis modular en MDF e impresión 3D que respete las proporciones icónicas del personaje sin perjudicar la estabilidad dinámica del péndulo invertido.
3. **Implementación y sintonización de control:** Programar la lectura sensorial filtrada y ajustar experimentalmente las ganancias $K_p$, $K_i$ y $K_d$ para lograr una respuesta rápida y estable ante perturbaciones.

---

# Listado de materiales

## Hardware y Estructura
| Componente | Cant. | Material | Proceso | Archivo asociado |
| :--- | :---: | :---: | :---: | :--- |
| Placas estructurales / carcasa | [N] | MDF [3 mm] | Corte láser | [Nombre archivo .dxf/.svg] |
| Soportes / piezas estéticas | [N] | PLA | Impresión 3D | [Nombre archivo .stl] |
| Ruedas | 2 | Plástico / Goma | Comercial | - |
| Pernos, tuercas y separadores | [N] | Acero / Latón | Comercial | - |

## Componentes electrónicos
| Componente | Cant. | Uso |
| :--- | :---: | :--- |
| Arduino UNO R3 | 1 | Unidad de procesamiento y control PID |
| Sensor IMU (MPU-6050 / MPU-9250) | 1 | Medición de ángulo y velocidad angular |
| Driver L298N | 1 | Etapa de potencia y control PWM de motores |
| Motores DC con caja reductora | 2 | Actuadores de tracción |
| Batería [Especificar voltaje/tipo] | [N] | Alimentación del sistema |
| Cables jumper / borneras / interruptor | [N] | Interconexión y encendido |

---

# Diseño

## Inspiración
El diseño exterior toma como referencia al **Creeper** de *Minecraft*. Su silueta alargada, simétrica y basada en prismas rectangulares se adapta de manera natural a la arquitectura vertical de un robot autobalancín:
- **Geometría favorable para fabricación:** Las caras planas permiten aprovechar el corte láser en MDF para lograr un ensamblaje rígido, liviano y con uniones limpias tipo encaje.
- **Identidad visual:** La proporción vertical y el rostro característico permiten disimular el chasis interno, la electrónica y las baterías dentro del volumen del personaje sin comprometer el acceso para mantenimiento.

<p align="center">
  <img src="./Multimedia/inspiracion_creeper.png" alt="Inspiración Creeper" width="200">
</p>

## Iteraciones y Diseño Final
- **Iteración 1 ([Título de tu primera versión]):** [Describe brevemente qué probaron inicialmente —por ejemplo, distribución de componentes, altura del centro de masa o tipo de uniones— y qué problema detectaron en las pruebas.]
- **Iteración 2 / Diseño final ([Título de la versión final]):** [Explica qué modificaron —por ejemplo, reubicación de baterías, refuerzo de soportes de motor o cambio en la fijación del sensor IMU— y cómo eso mejoró la estabilidad del balanceo.]

---

# Electrónica
La arquitectura electrónica separa la etapa lógica de la etapa de potencia para asegurar lecturas estables del sensor inercial:

- **Arduino UNO:** Ejecuta el algoritmo de filtrado y el lazo PID, enviando señales de dirección y PWM al driver.
- **Sensor MPU-6050 / MPU-9250:** Comunicado vía protocolo I2C (pines `A4`/`SDA` y `A5`/`SCL`), entrega lecturas de aceleración lineal y velocidad angular para estimar el ángulo de inclinación (*pitch*).
- **Driver L298N:** Recibe las señales digitales y PWM del Arduino y suministra la corriente necesaria a los motores DC desde la batería.
- **Alimentación:** [Indicar si alimentan el Arduino por `Vin` desde el regulador de 5V del L298N o con fuente separada, y el voltaje total del pack de baterías.]

<p align="center">
  <img src="./Multimedia/esquematico_electronica.png" alt="Esquemático de conexiones" width="700">
</p>

---

# Software y lógica
El código completo se encuentra en la carpeta [`./Codigo`](./Codigo/).

El sistema funciona mediante un lazo de control cerrado que busca mantener el ángulo de inclinación en el punto de equilibrio (`setpoint` ≈ 0°). Cuando el robot se inclina, los motores aceleran en la misma dirección de la caída para devolver la base bajo el centro de masa.

```mermaid
graph LR
    Ref(["Setpoint (0°)"]) --> Sum((("±")))
    Sum -->|"Error e(t)"| PID["Controlador PID<br/>(Arduino UNO)"]
    PID -->|"PWM / Dirección"| Act["Actuadores<br/>(L298N + Motores DC)"]
    Act -->|"Torque"| Planta["Planta<br/>(Robot Autobalancín)"]
    Planta --> Salida(["Ángulo real θ"])
    Planta --> Sensor["Sensor IMU +<br/>Filtro Complementario"]
    Sensor -->|"Ángulo medido (-)"| Sum
```

<p align="center">
  <img src="./Multimedia/diagrama_control.png" alt="Diagrama de bloques del sistema de control" width="800">
</p>

El programa opera a una frecuencia fija de **[ej. 200 Hz / cada 5 ms]** y se estructura en tres etapas:

1. **Calibración y lectura sensorial:** Al iniciar, el sensor toma muestras en reposo para calcular los *offsets* iniciales. En ejecución, el ángulo real se calcula fusionando el giroscopio y el acelerómetro mediante un filtro complementario (**[ej. 98% giroscopio / 2% acelerómetro]**) para evitar deriva (*drift*) y filtrar vibraciones mecánicas.
2. **Controlador PID:** Calcula la señal de control $u(t)$ a partir del error entre el ángulo objetivo y el medido:
   - **Proporcional ($K_p$ = [valor]):** Entrega la respuesta principal proporcional a la inclinación.
   - **Integral ($K_i$ = [valor]):** Corrige el error en estado estacionario (incluye límite *anti-windup*).
   - **Derivativo ($K_d$ = [valor]):** Amortigua la velocidad de inclinación para reducir oscilaciones.
3. **Accionamiento y seguridad:** Compensa la zona muerta de los motores aplicando un PWM mínimo (`MIN_PWM = [valor]`) y corta la potencia automáticamente si el ángulo excede el límite de caída (`ANGULO_CORTE = [ej. 45° o 60°]`).

<details>
<summary>Ver diagrama de flujo de la lógica</summary>

```mermaid
graph TD
    A([Inicio]) --> B[Configurar Serial, I2C y Pines]
    B --> C[Inicializar y calibrar IMU]
    C --> D([Loop Principal])
    D --> E{¿Se cumplió tiempo de muestreo dt?}
    E -- No --> D
    E -- Sí --> F[Leer IMU y calcular ángulo filtrado]
    F --> G{"¿|Ángulo| > Ángulo de corte?"}
    G -- Sí --> H[Detener motores y resetear integral]
    G -- No --> I[Calcular salida PID]
    I --> J[Aplicar PWM y dirección a L298N]
    H --> D
    J --> D

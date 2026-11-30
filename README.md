# Proyecto Mecatrónica ME4250 - CREEPERBOT

<p align="center">
  <img width="300" alt="Render CAD CREEPERBOT" src="./Multimedia/render_cad.png" />
  <img width="300" alt="Prototipo Final CREEPERBOT" src="./Multimedia/robot_final.jpeg" />
</p>

## Integrantes
- Camila Alfaro
- Iván Garrido
- Ignacio Torres
- M. Celeste Zarate

## Equipo Docente
- **Profesor:** Harold Valenzuela Coloma
- **Auxiliares:** Emilia Gutiérrez, Benjamín Bou
- **Ayudantes:** Fernanda Echeverría, Joaquín Zúñiga, Hernán Reyes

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
El presente repositorio contiene la documentación, código fuente, planos y modelos CAD correspondientes al desarrollo de **CREEPERBOT**, un robot autobalancín diseñado y construido para el curso ME4250 Mecatrónica (DIMEC, Universidad de Chile).

El prototipo opera como un péndulo invertido sobre dos ruedas capaz de mantener su verticalidad de forma autónoma frente a perturbaciones. Su diseño exterior está inspirado en el **Creeper** de *Minecraft*, combinando una carcasa liviana de cartón con un chasis estructural multinivel en MDF de 3 mm modelado en Fusion 360. Esta arquitectura interna optimiza la altura del centro de masa y facilita el montaje, cableado y mantenimiento de la electrónica.

A nivel de control, el robot utiliza un **Arduino UNO** que procesa en tiempo real los datos de inclinación del módulo inercial **MPU-92.65** mediante un filtro complementario. Un algoritmo **PID** con compensación de velocidad en C++ comanda dos motorreductores DC TT a través de un puente H **L298N**, demostrando la aplicación práctica de dinámica de cuerpos rígidos y control en lazo cerrado.

**Características principales:**
- **Modelado CAD:** Chasis multinivel y carcasa diseñados en Fusion 360, con estimación de centro de masa a ~6 cm sobre el eje de las ruedas.
- **Fabricación:** Corte láser en MDF de 3 mm y barras de madera para el chasis; carcasa exterior en cartón con apoyos estabilizadores.
- **Electrónica:** Integración de Arduino UNO, IMU MPU-92.65 (I2C), driver L298N y motorreductores DC TT (1:48).
- **Control:** Lazo PID a 200 Hz con calibración automática, *anti-windup*, compensación de velocidad sin encoders y corte por caída.

---

# Objetivos
El objetivo principal de este proyecto es diseñar, fabricar e integrar un robot autobalancín funcional inspirado en la estética de un Creeper, implementando un controlador PID capaz de mantener el equilibrio dinámico del sistema.

Para lograrlo, el desarrollo se enfoca en:
1. **Diseño estructural y estético:** Construir un chasis modular liviano que mantenga bajo el centro de masa y permita montar de forma limpia una carcasa representativa del personaje.
2. **Integración electrónica:** Conectar y alimentar de forma estable el Arduino UNO, el sensor MPU-92.65, el driver L298N y los motorreductores DC TT.
3. **Control automático:** Implementar la lectura sensorial filtrada y sintonizar un controlador PID con compensación de velocidad que estabilice el robot y frene desplazamientos no deseados.

---

# Listado de materiales

## Estructura y Hardware
| Componente | Cant. | Material | Proceso | Archivo asociado |
| :--- | :---: | :---: | :---: | :--- |
| Placas estructurales (3 niveles) | 3 | MDF 3 mm | Corte láser | [Chasis / Niveles] |
| Barras estructurales ($\varnothing 6\text{ mm}$) | 12 | Madera | Corte manual | [Chasis] |
| Soportes / separadores | 9 | Impresión 3D / Comercial | - | [Soportes] |
| Carcasa Creeper | 1 | Cartón | Fabricación manual | [Carcasa] |
| Ruedas | 2 | Plástico / Goma | Comercial | - |
| Pernos, tuercas y tornillos | Varios | Acero | Comercial | - |

## Componentes electrónicos
| Componente | Cant. | Uso |
| :--- | :---: | :--- |
| Arduino UNO R3 | 1 | Unidad de procesamiento y control PID |
| Módulo IMU MPU-92.65 | 1 | Medición de inclinación (*pitch*) y velocidad angular |
| Driver L298N (Doble puente H) | 1 | Etapa de potencia y control PWM bidireccional (hasta 2A) |
| Motorreductor DC TT (1:48) | 2 | Actuadores de tracción con doble eje |
| Pilas / Baterías | 2 | Fuente de alimentación principal del sistema |
| Portapilas en serie | 1 | Soporte y conexión en serie de las pilas |
| Interruptor (Switch) | 1 | Corte general de energía |
| Cables jumper | Varios | Interconexión de señales y potencia |


---

# Diseño

## Inspiración y Carcasa
La estética de **CREEPERBOT** toma como referencia al Creeper de *Minecraft*. Su geometría prismática se adapta naturalmente a la disposición vertical de un robot autobalancín:

<p align="center">
  <img src="./Multimedia/inspiracion_creeper.png" alt="Inspiración Creeper" width="200">
</p>

- **Estética liviana:** La carcasa fabricada en cartón replica la silueta y el rostro característico del personaje sin añadir masa excesiva en la zona superior.
- **Montaje y seguridad:** La carcasa entra a presión y se fija a las barras de anclaje del chasis (37 mm). Además, las patas frontales y posteriores actúan como **apoyos estabilizadores** cuando el robot se encuentra en reposo.



## Arquitectura del Chasis y Centro de Masa
El chasis fue diseñado como una estructura rígida de **3 niveles en MDF de 3 mm** unidos por barras de madera y tornillos, incluyendo ventanas para el ruteo ordenado de cables y anclajes dedicados para cada componente:
- **Nivel inferior (Base):** Aloja el portapilas en la parte más baja (reduciendo el centro de masa y facilitando el cambio de baterías), los motores TT en los costados y el driver L298N encima para mantener cables cortos hacia potencia y motores.
- **Nivel intermedio:** Sostiene el Arduino UNO con pernos y separadores, dejándolo accesible para reprogramación al retirar la carcasa.
- **Nivel superior:** Ubica el sensor **MPU-92.65** centrado y alineado paralelamente al eje de rotación de las ruedas, maximizando el radio de giro para captar con mayor sensibilidad las variaciones de inclinación (*pitch*).

Mediante estimación en CAD con masas aproximadas, el **centro de masa (CM)** se ubica a **~6 cm sobre el eje de rotación de las ruedas**.

---

# Electrónica
La etapa de alimentación conecta el portapilas en serie a un **interruptor de corte general** que alimenta directamente el módulo **L298N**. Desde el regulador integrado del L298N se suministran **5V estables hacia el Arduino UNO** compartiendo tierra común (`GND`). El sensor **MPU-92.65** se alimenta a **3.3V** y se comunica por bus **I2C** (`A4`/`SDA` y `A5`/`SCL`, dirección `0x68`).

### Conexiones principales (Pinout)
| Subsistema | Pines Arduino | Notas |
| :--- | :---: | :--- |
| Motor Izquierdo (L298N) | `ENA = 10`, `IN1 = 9`, `IN2 = 8` | Factor de ajuste `ajusteIzq = 0.7` |
| Motor Derecho (L298N) | `ENB = 3`, `IN3 = 4`, `IN4 = 5` | Factor de ajuste `ajusteDer = 1.0` |
| Sensor MPU-92.65 (I2C) | `SDA = A4`, `SCL = A5` | Alimentación `3.3V` y `GND` |

<p align="center">
  <img src="./Multimedia/esquematico_electronica.png" alt="Diagrama esquemático de conexiones" width="700">
</p>

---

# Software y lógica
El código fuente completo se encuentra en la carpeta [`./Codigo`](./Codigo/) (`PID.ino`).

El sistema opera en lazo cerrado buscando mantener el ángulo de inclinación (*pitch*) en el punto de equilibrio calibrado (`setpoint`). Ante cualquier inclinación, los motores aceleran en la dirección de la caída para devolver la base bajo el centro de masa.

```mermaid
graph LR
    Ref(["Setpoint calibrado"]) --> Sum((("±")))
    Sum -->|"Error e(t)"| PID["Controlador PID +<br/>Compensación Kv (Arduino)"]
    PID -->|"PWM / Dirección"| Act["Actuadores<br/>(L298N + Motores TT)"]
    Act -->|"Torque"| Planta["Planta<br/>(CREEPERBOT)"]
    Planta --> Salida(["Ángulo real θ"])
    Planta --> Sensor["MPU-92.65 +<br/>Filtro Complementario"]
    Sensor -->|"Ángulo medido (-)"| Sum
```

El programa se ejecuta a una frecuencia fija de **200 Hz** (`PERIODO = 5000` µs / cada 5 ms) y se organiza en cuatro pilares:

1. **Calibración y filtro complementario:** Al encender, el sistema espera 2 segundos y promedia **500 lecturas en reposo** para calcular el *offset* del giroscopio (`gy_offset`) y el ángulo de equilibrio real (`setpoint`). En ejecución, lee 12 bytes vía I2C desde el registro `0x3B` y fusiona **98% giroscopio (`gyroY`) y 2% acelerómetro (`anguloAcel` vía `atan2`)** para obtener una estimación estable sin deriva.
2. **Frenado automático (sin encoders):** Para evitar que el robot acelere indefinidamente al intentar equilibrarse, estima su velocidad suavizando la señal de salida (`velEstimada = 0.95 * velEstimada + 0.05 * salida`) y ajusta dinámicamente el `setpoint` con $K_v = 0.05$ (acotado a $\pm 5^\circ$).
3. **Controlador PID:** Calcula la señal de control a partir del error corregido con ganancias **$K_p = 18.0$**, **$K_i = 1$** y **$K_d = 1$**:
   - La componente integral cuenta con saturación (*anti-windup*) en el rango `[-20, 20]`.
   - La componente derivativa utiliza directamente la velocidad angular medida por el giroscopio (`gyroY`) para reducir ruido.
4. **Accionamiento y seguridad:**
   - **Corte por caída:** Si `|pitch - setpoint| > 45°` (`anguloCaida = 45`), los motores se detienen de inmediato y se reinician `integral` y `velEstimada`.
   - **Zona muerta y balanceo de ruedas:** Señales con `vel < 5` detienen los motores; el resto se remapea desde `velMin = 60` hasta `255` para vencer la fricción estática, aplicando `ajusteIzq = 0.7` y `ajusteDer = 1.0` para igualar la velocidad real de ambos motores.

<details>
<summary>Ver diagrama de flujo de la lógica</summary>

```mermaid
graph TD
    A([Inicio]) --> B[Configurar pines L298N, I2C y despertar MPU]
    B --> C[Calibrar: promediar 500 lecturas para gy_offset y setpoint]
    C --> D([Loop Principal])
    D --> E{¿dt >= 5 ms / 200 Hz?}
    E -- No --> D
    E -- Sí --> F[Leer MPU-92.65 y calcular pitch con filtro 98/2]
    F --> G{"¿|pitch - setpoint| > 45°?"}
    G -- Sí --> H[Detener motores, integral = 0, velEstimada = 0]
    G -- No --> I[Corregir setpoint con Kv * velEstimada]
    I --> J[Calcular PID con anti-windup ±20]
    J --> K[Actualizar velEstimada y mover motores con velMin=60]
    H --> D
    K --> D
```
</details>

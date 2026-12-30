# stm32-semáforo
Semáforo de dos calles con botón peatonal y consola serial (UART) en STM32 (Nucleo-F446RE). Implementado en C con STM32CubeMX y HAL.

> <img width="700" alt="IMG_20261229_212642178~2" src="https://github.com/user-attachments/assets/0da8df37-6fa9-4e26-908a-923b246349f4" />

> [ver video en YouTube](https://youtu.be/T9w8Kex9fJw)

## ¿Qué hace?

- Controla dos calles (A y B) con 3 LEDs cada una: rojo, amarillo y verde.
- Nunca hay dos calles en verde al mismo tiempo.
- Un botón peatonal (el botón azul de la placa en este caso) es el que solicita el cruce. El peatón espera a que termine el amarillo; entonces las dos calles se ponen en rojo y se enciende el LED de la placa (LD2) que representa el cruce peatonal durante 5 segundos.
- Una consola por UART (por ejemplo, PuTTY) permite ver el estado de la calle y cambiar el tiempo de la luz verde sin reprogramar la placa.

## Hardware

- Placa STM32 Nucleo-F446RE y cable USB
- 6 LEDs (2 rojos, 2 amarillos, 2 verdes)
- 6 resistencias de 330 Ω
- Protoboard
- 7 jumpers macho-macho (verificar cantidad según el montaje final)

## Conexiones

Cada LED va así: pin de la placa → resistencia de 330 Ω → pata larga del LED → pata corta → GND.

| LED | Pin Arduino | Pin del chip |
|---|---|---|
| Calle A rojo | A0 | PA0 |
| Calle A amarillo | A1 | PA1 |
| Calle A verde | A2 | PA4 |
| Calle B rojo | A3 | PB0 |
| Calle B amarillo | A4 | PC1 |
| Calle B verde | A5 | PC0 |
| Peatón (LED de la placa) | — | PA5 |
| Botón peatón (botón azul B1) | — | PC13 |

Todos los LEDs comparten GND (el riel de la protoboard conectado a un pin GND de la placa).

## ¿Cómo funciona?

El semáforo es una máquina de estados: el sistema está en un solo estado a la vez y cambia al siguiente cuando termina su tiempo. Nunca se usa HAL_Delay, así que el botón y la consola siguen atendiéndose siempre.

```text
A_VERDE -> A_AMARILLO -> TODO_ROJO -> B_VERDE -> B_AMARILLO -> TODO_ROJO -> A_VERDE ...

Si hay un peatón esperando, después de TODO_ROJO, pasa por PEATON
(ambos semáforos en rojo y LD2 encendido durante 5 s) antes de volver a ponerse el semáforo en verde.

El estado TODO_ROJO es un tiempo de seguridad de 1 s que ocurre siempre entre una fase y otra, para que los 
vehículos que entraron al cruce con el amarillo terminen de salir. No es lo mismo que PEATON: ese solo ocurre 
cuando alguien presionó el botón, dura 5 s y enciende el LED de la placa (LD2).
```

| Estado | Duración |
|---|---|
| Verde | 5 s por defecto (configurable de 1 a 60 s) |
| Amarillo | 2 s |
| Todo rojo | 1 s |
| Peatón | 5 s |

El ciclo completo predeterminado dura 16 s y cambia si se usa set_time. Si un peatón pidió cruzar, el rojo se alarga 5 s más en esa vuelta.

## Consola serial

Conexión por el puerto COM virtual del ST-LINK, **115200 baudios**.

| Comando | ¿Qué hace? |
|---|---|
| `help` | Lista los comandos |
| `status` | Muestra el estado actual, tiempo del verde, si hay peatón pendiente y tiempo encendido |
| `ped` | Pide el cruce del peatón (igual que el botón azul) |
| `set_time N` | Cambia la duración del verde a N segundos (1 a 60) |

## Organización del código

| Archivo | Responsabilidad |
|---|---|
| `main.c` | Inicialización y ciclo principal |
| `board.c/.h` | Luces, tiempo y botón con interrupción y antirrebote |
| `traffic.c/.h` | Máquina de estados del semáforo |
| `uart.c/.h` | Transmisión por UART y recepción con interrupción |
| `ring_buffer.c/.h` | Buffer circular entre la interrupción de la UART y el programa principal |
| `cli.c/.h` | Intérprete de comandos de la consola |

La lógica (`traffic`, `cli`, `ring_buffer`) no depende de la placa; solo `board` y `uart` tocan el hardware.

## Conceptos usados

- GPIO como salida y entrada con interrupción externa (EXTI) y NVIC
- Antirrebote por software (ventana de 200 ms)
- UART con interrupción y buffer circular
- Máquinas de estados no bloqueantes
- Sección crítica para compartir una bandera entre la interrupción y el programa principal
- Configuración con CubeMX (`.ioc`) y uso de HAL

## ¿Cómo compilar y cargar?

1. Abrir el proyecto en STM32CubeIDE.
2. Compilar con el martillo (Build).
3. Conectar la placa por USB y presionar Debug o Run. STM32CubeIDE programa (flashea) la placa automáticamente, no hace falta otro paso.
4. Abrir una terminal serial a 115200 en el puerto *STLink Virtual COM Port*.

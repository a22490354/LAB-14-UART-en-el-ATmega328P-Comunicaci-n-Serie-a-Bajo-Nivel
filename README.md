# LAB-14-UART-en-el-ATmega328P-Comunicaci-n-Serie-a-Bajo-Nivel

# Semana 14 

**Curso:** Lenguajes de Interfaz (SCC-1014)
**Unidad 4:** Programación de Dispositivos
**Alumno:** Hernandez Garcia Martin, Torres Medrano Joahan
**Instituto Tecnológico de Mexicali (TecNM)**

Comunicación serie configurando directamente los registros del UART del ATmega328P (sin `Serial.begin`).

## 📁 Contenido

| Archivo | Descripción |
|---|---|
| `lab14a/lab14a.ino` | **TX:** envía "Hola Mundo" cada segundo a 9600 baudios. Incluye el reto de 115200 con `U2X0` y las funciones `uart_tx()` / `uart_print()`. |
| `lab14b/lab14b.ino` | **RX:** eco de caracteres, conversión a mayúsculas, comando `q` para salir y envío de números 0–99 con `itoa`. |
| `lab14c/lab14c.ino` | **Protocolo de comandos:** controla el LED del pin 13 por UART. |

## ⚙️ Configuración del UART

```c
UBRR0  = 103;                              // 9600 baudios @ 16 MHz
UCSR0B = (1 << TXEN0) | (1 << RXEN0);      // Habilita TX y RX
UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);    // Formato 8N1
```

## Comandos (Lab 14c)

| Comando | Acción | Respuesta |
|---|---|---|
| `1` | Enciende LED | `A` |
| `0` | Apaga LED | `B` |
| `2` | Parpadea 3 veces | `C` |
| `T` | Lee temperatura interna (ADC) | `T=xx C (ADC=yyy)` |
| otro | Comando desconocido | `?` |


## Video
https://drive.google.com/drive/folders/1DclDfmdf-cA3QDcM6rxA740jOnuIjse0?usp=sharing

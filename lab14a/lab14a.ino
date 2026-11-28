
 #define USAR_115200


#define USAR_MENSAJE_RETO1 0


void uart_tx(char c) {
    
    while (!(UCSR0A & (1 << UDRE0)));
    
    UDR0 = c;
}


void uart_print(const char *str) {
    while (*str != '\0') {
        uart_tx(*str);
        str++;
    }
}

void setup() {
#ifdef USAR_115200
    
    UCSR0A |= (1 << U2X0);   // Activa doble velocidad
    UBRR0 = 16;
#else

    UCSR0A &= ~(1 << U2X0);  // Velocidad normal (por si quedó activado)
    UBRR0 = 103;
#endif


    UCSR0B = (1 << TXEN0) | (1 << RXEN0);


    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void loop() {
#if USAR_MENSAJE_RETO1
    uart_print("Hola desde el ATmega328P\r\n");   // Reto 1
#else
    uart_print("Hola Mundo\r\n");                
#endif

    delay(1000);  // Un mensaje cada segundo
}



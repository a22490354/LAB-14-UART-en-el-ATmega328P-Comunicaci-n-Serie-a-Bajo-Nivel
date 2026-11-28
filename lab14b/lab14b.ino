

#include <stdlib.h>   // itoa()


#define MODO_RETO3_NUMEROS 1


void uart_tx(char c) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}


char uart_rx(void) {
    while (!(UCSR0A & (1 << RXC0)));
    return UDR0;
}


void uart_print(const char *str) {
    while (*str) {
        uart_tx(*str++);
    }
}


void uart_tx_num(int num) {
    char buffer[7];          
    itoa(num, buffer, 10);   
    uart_print(buffer);
}

void setup() {
    UBRR0 = 103;                               
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);      
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);    
}

void loop() {
#if MODO_RETO3_NUMEROS
   
    for (int i = 0; i <= 99; i++) {
        uart_tx_num(i);
        uart_print("\r\n");
        delay(500);
    }
#else
    
    while (!(UCSR0A & (1 << RXC0)));

    
    char c = UDR0;


    if (c == 'q') {
        uart_print("\r\nAdios\r\n");
        while (1);   
    }

    if (c >= 'a' && c <= 'z') {
        c = c - 32;
    }

    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
#endif
}

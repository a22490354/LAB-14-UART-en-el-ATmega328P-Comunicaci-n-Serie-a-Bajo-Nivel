

#include <stdlib.h>   // itoa()


void uart_tx(char c) {
    while (!(UCSR0A & (1 << UDRE0)));   
    UDR0 = c;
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


uint16_t leer_adc_temperatura(void) {
    
    ADMUX = (1 << REFS1) | (1 << REFS0) | (1 << MUX3);

   
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    delay(5);   

   
    ADCSRA |= (1 << ADSC);              
    while (ADCSRA & (1 << ADSC));       

    ADCSRA |= (1 << ADSC);              
    while (ADCSRA & (1 << ADSC));

    return ADC;   
}

void comando_temperatura(void) {
    uint16_t lectura = leer_adc_temperatura();

    
    long t = ((long)lectura * 100L - 32431L) / 122L;

 
    uart_print("T=");
    uart_tx_num((int)t);
    uart_print(" C (ADC=");
    uart_tx_num((int)lectura);
    uart_print(")\r\n");
}


void parpadear_3_veces(void) {
    for (int i = 0; i < 3; i++) {
        PORTB |= (1 << PB5);    // Enciende
        delay(500);
        PORTB &= ~(1 << PB5);   // Apaga
        delay(500);
    }
}

void setup() {
    UBRR0 = 103;                               // 9600 baudios
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);      // Habilitar TX y RX
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);    // 8N1


    DDRB |= (1 << PB5);
    PORTB &= ~(1 << PB5);   // Empieza apagado
}

void loop() {
  
    while (!(UCSR0A & (1 << RXC0)));   
    char c = UDR0;                      

    if (c == '\n' || c == '\r') {
        return;
    }

    
    if (c == '1') {
        PORTB |= (1 << PB5);     
        uart_tx('A');             
    } else if (c == '0') {
        PORTB &= ~(1 << PB5);     // Apagar LED
        uart_tx('B');             // Confirmación: "Apagado"
    } else if (c == '2') {
        parpadear_3_veces();      // Reto 1
        uart_tx('C');             // Confirmación: "Parpadeo terminado"
    } else if (c == 'T') {
        comando_temperatura();    // Reto 2 (bono)
    } else {
        uart_tx('?');             // Comando desconocido
    }
}

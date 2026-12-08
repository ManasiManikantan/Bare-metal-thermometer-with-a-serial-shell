    #include<stdio.h>
    #include <avr/io.h>
    #include <util/delay.h>
    #include <avr/interrupt.h>
    #include <util/atomic.h>

    volatile uint32_t counter = 0;
    volatile unsigned char recieve;
    volatile uint8_t newByte = 0;

    ISR(TIMER0_COMPA_vect){
        counter++;
    }

    ISR(USART_RX_vect){
    recieve = UDR0;
    newByte = 1;

    }

    unsigned char recieveMessage(){
        return recieve;
    }

    void sendMessage(unsigned char data){

        while(!(UCSR0A & (1 << UDRE0))){
            //wait until finished  
        }
        UDR0 = (uint8_t)data;
        
        
    }
        
        

    uint32_t millis(){
        
        ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
        {
            return counter;
        }
        
    }

    void timer0_init(){
        OCR0A = 0xF9; //picking register for final number (249)

        TCCR0A |= (1 << WGM01); //setting compare mode - when it reaches final count reset to 0

        //setting the clock to prescale 64
        TCCR0B |= (1<< CS01); // start timer
        TCCR0B |= (1<< CS00);


        //turning on timer interrupt
        TIMSK0 |= (1 << OCIE0A); 

        sei(); // settup up master switch to allow intrrupts to answer 
    }

    void uart_init(){

        UBRR0H = (unsigned char)(0x67 >> 8); //baud rate 9600
        UBRR0L = (unsigned char)(0X67);
        UCSR0B |= (1 <<RXEN0) | (1 << TXEN0); //enable pin RX and TX
        UCSR0B |= (1 <<RXCIE0); //enable interrupt for RX
        UCSR0C |= (3 << UCSZ00); // size is 8 bits
    }

    int main(void)
    {
    timer0_init();
    uart_init();
    unsigned char i;
    unsigned long previousMillis = 0;

        /* Define pull-ups and set outputs high */
        /* Define directions for port pins */
        DDRB |=  (1<<PB5); // 1 for output, 0 for input

        while(1)
        {
            unsigned long currentMillis = millis();

            /* Toggle the output pin */ 
            if((currentMillis - previousMillis) >= 500){
                previousMillis = currentMillis;
                PORTB ^= (1<<PB5); // 1 for high, 0 for low
                sendMessage('A');
            }
            if(newByte){
                newByte = 0;
                sendMessage(recieveMessage());
            }
            
                
        }
        return 0;
        

    }
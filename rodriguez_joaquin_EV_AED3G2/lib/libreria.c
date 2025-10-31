/*
Para Deshabilitar:

__disable_irq();
Para Habilitar:

__enable_irq();

void dht11_init(dht11_t* sensor);
bool dht11_read(dht11_t* sensor);
typedef struct {
    // Configuración
    GPIO_TypeDef* port;       
    uint16_t      pin_num;    
    
    // Datos
    float         temperature;
    float         humidity;
} dht11_t;

la funcion dht_read es la principal, se encarga de leer el valor del sensor mismo
y al ser de caracter booleano devuelve true(1) o false (0), true hace referencia 
a que la lectura fue exitosa, si devuelve false indica que algo fallo.

true: Si la lectura fue exitosa (incluyendo el checksum).

false: Si algo falló (tiempo crítico superado o checksum incorrecto).
*/
#include "stm32f103xb.h"
#include "libreria.h"
#include "stdbool.h"
int tiempo_pasado=0, tiempo_total=0;
int i=0;
void dht11_init(dht11_t* sensor){
    if(sensor -> port == GPIOA) RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN;
    if(sensor -> port == GPIOB) RCC -> APB2ENR |= RCC_APB2ENR_IOPBEN;
    if(sensor -> port == GPIOC) RCC -> APB2ENR |= RCC_APB2ENR_IOPCEN;
    if(sensor -> port == GPIOD) RCC -> APB2ENR |= RCC_APB2ENR_IOPDEN;
    if(sensor -> port == GPIOE) RCC -> APB2ENR |= RCC_APB2ENR_IOPEEN;

    if(sensor -> pin_num <8){
        sensor -> port -> CRL &=~ (0xF<<(sensor -> pin_num)*4);
        sensor -> port -> CRL |= (0x4<<(sensor -> pin_num)*4);
    }
    else{
        sensor -> port -> CRH &=~ (0xF<<((sensor -> pin_num)%8)*4);
        sensor -> port -> CRH |= (0x4<<((sensor -> pin_num)%8)*4);
    }
}

bool dht11_read(dht11_t* sensor){
    sensor -> port -> BSRR |= ((1<<sensor -> pin_num)+16);
    //mcu signal
    while(tiempo_pasado<18 && (sensor -> port -> IDR & (1<<(sensor -> pin_num)))){
        tiempo_pasado++;
        delay_us(1);
    }
    if(tiempo_pasado>=18 && !(sensor -> port -> IDR & (1<<(sensor -> pin_num)))) return false;
    tiempo_total+=tiempo_pasado;
    tiempo_pasado=0;
    //mcu pull up voltaje y espera a dht
    sensor -> port -> BSRR |= (1<<(sensor -> pin_num));
    while(tiempo_pasado<40 && (sensor -> port -> IDR & (1<<(sensor -> pin_num)))){
        tiempo_pasado++;
        delay_us(1);
    }
    if(tiempo_pasado>=40 && !(sensor -> port -> IDR & (1<<(sensor -> pin_num)))) return false;
    tiempo_total+=tiempo_pasado;
    tiempo_pasado=0;
    //respuesta del dht
    while(tiempo_pasado<80 && (sensor -> port -> IDR & (1<<(sensor -> pin_num)))){
        tiempo_pasado++;
        delay_us(1);
    }
    if(tiempo_pasado>=80 && !(sensor -> port -> IDR & (1<<(sensor -> pin_num)))) return false;
    tiempo_total+=tiempo_pasado;
    tiempo_pasado=0;
    //data trasmiter
    for(i=0;i<40;i++){
        tiempo_pasado++;
        delay_us(1);
        
    }
}
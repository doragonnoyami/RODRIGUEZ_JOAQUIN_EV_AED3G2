#ifndef LIBRERIA_H
#define LIBRERIA_H
#include "stm32f103xb.h"
#include "stdbool.h"
#include <stdint.h>
void dht11_init(dht11_t*);
bool dht11_read(dht11_t*);
typedef struct {
    // Configuración
    GPIO_TypeDef* port;       
    uint16_t      pin_num;    
    
    // Datos
    float         temperature;
    float         humidity;
} dht11_t;
#endif
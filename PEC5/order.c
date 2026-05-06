/*
* File: order.c
* Author: Sergi Martínez
* Description: Archivo de implementacion para la gestion de pedidos
*/

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "order.h" // importamos el archivo de cabecera

// leemos los datos introducidos para rellenar la tupla (tOrder)
void readOrder(tOrder *order) {
    printf("DESCRIPTION?\n");
    // no necesitamos & porque es un string y un vector es realmente un puntero
    scanf("%s", order->description); 
    
    printf("BASE PRICE?\n");
    // ponemos & porque basePrice es un float, no un string
    scanf("%f", &order->basePrice);
    
    printf("DISCOUNT?\n");
    scanf("%d", &order->discount);
    
    printf("DISTANCE?\n");
    scanf("%f", &order->distance);
}

// calculo del precio final del pedido
void calculateFinalPrice(tOrder *order) {
    float shippingCosts = 0.0;
    
    // calculamos el envio segun la distancia
    if (order->distance < 5.0) {
        shippingCosts = 2.0;
    } else {
        shippingCosts = 5.0;
    }
    METER EN CONSTANTES
    // Precio Final = precio base - descuento + gastos de envio
    order->finalPrice = order->basePrice - (float)order->discount + shippingCosts;
}

// comparamos los pedidos y guardamos el mejor
void compareOrders(tOrder order1, tOrder order2, tOrder *bestOrder) {
    bool order1Wins = false;

    // si el precio final del pedido 1 es menor que el 2, gana el pedido 1
    if (order1.finalPrice < order2.finalPrice) {
        order1Wins = true;
    } 
    // en caso de empate en el precio final, gana el pedido con menor precio base
    else if (order1.finalPrice == order2.finalPrice) {
        if (order1.basePrice < order2.basePrice) {
            order1Wins = true;
        }
        /* Criterio 3: Si persiste el empate, gana el SEGUNDO pedido. 
           Por tanto, si son iguales, order1Wins se queda en false */
    }

    /* Guardamos la tupla ganadora entera en la "bolsa vacía" (*bestOrder) */
    if (order1Wins == true) {
        *bestOrder = order1;
    } else {
        *bestOrder = order2;
    }
}

/* 4. Imprimir el mejor pedido */
void printOrder(tOrder order) {
    /* Aquí usamos el punto (.) en vez de la flecha (->) porque 
       'order' se ha pasado por copia (valor), no por puntero */
    printf("DESCRIPTION: %s\n", order.description);
    printf("BASE PRICE: %.2f\n", order.basePrice);
    printf("DISCOUNT: %d\n", order.discount);
    printf("DISTANCE: %.2f\n", order.distance);
    printf("FINAL PRICE: %.2f\n", order.finalPrice);
}
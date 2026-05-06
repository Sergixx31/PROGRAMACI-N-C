/*
* File: order.h
* Author: Sergi Martínez
* Description: Archivo cabezera para la gestión de pedidos
*/

#define MAX_DESC_LENGTH 51 // maximo de caracteres para la descripción del pedido

// tupla para los pedidos
typedef struct {
    char description[MAX_DESC_LENGTH];
    float basePrice; // precio base
    int discount; // descuento 0/10
    float distance; // distancia en km
    float finalPrice; // precio final
} tOrder;


// leemos los datos que introduzca el usuario para el pedido
void readOrder(tOrder *order);

// calcular el precio final del pedido a prtir de tOrder
void calculateFinalPrice(tOrder *order);

// comaparar los dos pedidos y guardamos el mejor 
void compareOrders(tOrder order1, tOrder order2, tOrder *bestOrder);

// mostrar el mejor pedido
void printOrder(tOrder order);

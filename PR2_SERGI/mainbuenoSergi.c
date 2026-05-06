/*
* File: main.c
* Author: Sergi
* Description: PR2-Smart Grid Management
*/

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX_FILE_NAME 100+1 //tamaño máximo del nombre del archivo
#define MAX_LINE 514 //tamaño máximo de una línea del archivo
#define MAX_NAME_LENGTH 25+1 //tamaño máximo del nombre de un nodo
#define SECTORS_PER_NODE 5 //número de sectores por nodo
#define MAX_NODES 20 //número máximo de nodos
#define OVERLOAD_TOTAL 500.0 //consumo total que define sobrecarga
#define OVERLOAD_SECTOR 150.0 //consumo por sector que define sobrecarga

// Tipos de datos de sectores, industry = 1...
typedef enum {INDUSTRY = 1, RESIDENTIAL, TRANSPORT, SERVICES, SANITARY} tSectorType; 

// Almacenamos los datos de un sector
typedef struct {   
    tSectorType sector; // tipo de sector (industry, residential...)
    float currentConsumption; // consumo actual en kW
} tSectorData;

// Agrupamos un nodo y su lista de sectores
typedef struct {    
    char nodeName[MAX_NAME_LENGTH]; // nombre del nodo
    tSectorData sectorList[SECTORS_PER_NODE]; // lista de sectores del nodo
} tGridNode;

// predeclaración de acciones y funciones
void loadGridDataFromFile(const char* filename, tGridNode nodes[], int* nodeCount, bool* isRead);

// recibe un nodo y revuelve la suma (ejercicio 1)
float sumConsumption(tGridNode node);

// recibe un nodo y revuelve el consumo medio (ejercicio 2)
float avgConsumption(tGridNode node);

// recibe un nodo y revuelve si está sobrecargado (ejercicio 3)
bool isOverloaded(tGridNode node);

// recibe un nodo y un tipo de sector y revuelve el consumo del sector (ejercicio 4)
float consumptionPerSector(tGridNode node, tSectorType sector);

// recibe un tipo de sector y revuelve el nombre del sector (ejercicio 4)
char* getSectorName(tSectorType sector);

// main
int main() {
    tGridNode nodes[MAX_NODES]; // vector para almacenar los nodos  
    bool isRead; // resultado de la lectura del archivo
    int i;
    int nodeCount; // número de nodos cargados
    char filename[MAX_FILE_NAME]; // nombre del archivo a leer
    int selectedSectorInt; // lee el sector del usuario
    tSectorType selectedSector; // sector seleccionado por el usuario
    float totalSectorConsumption = 0.0; // consumo total del sector seleccionad

    // Carga de datos desde el archivo
    printf("--- SMART GRID MANAGEMENT SYSTEM (PR2) ---\n");
    printf("LOAD DATA FROM FILE. ENTER FILE NAME >>\n");
    scanf("%s", filename);  
    
    // Cargamos los datos del archivo
    loadGridDataFromFile(filename, nodes, &nodeCount, &isRead);  
    
    if (isRead) {
        // Ejercicio 5: Validacion de entrada de sector
        do { // bucle que se repite hasta que el usuario introduce un numero valido
            printf("SELECT SECTOR (1-INDUSTRY, 2-RESIDENTIAL, 3-TRANSPORT, 4-SERVICES, 5-SANITARY)\n>>\n");
            scanf("%d", &selectedSectorInt);
            // si el numero no está dentro del rango, vuelve a empezar el bucle
            if (selectedSectorInt < 1 || selectedSectorInt > 5) {
                printf("INVALID DATA, TRY AGAIN!\n");
            }
        } while (selectedSectorInt < 1 || selectedSectorInt > 5);
        
        // convertimos el numero al tipo de sector
        selectedSector = (tSectorType)selectedSectorInt;

        // ejercicio 6
        printf("NODE_NAME AVG_CONS OVERLOADED (1-TRUE, 0-FALSE)\n");
        printf("--------------------------------------------------\n");
        
        // recorremos todos los nodos para calcular el consumo medio
        // si están sobrecargados, el consumo del sector seleccionado, sumando este último al total del sector
        for (i = 0; i < nodeCount; i++) {
            // llamamos a las funciones para calcular la medai y sobrecarga
            float avg = avgConsumption(nodes[i]);
            bool overloaded = isOverloaded(nodes[i]);
            float consumptionSector = consumptionPerSector(nodes[i], selectedSector);

            // sumamos el consumo del sector especifico 
            totalSectorConsumption = totalSectorConsumption + consumptionSector;
            
            // usamos if para mostrar si es 1 o 0 dependiendo de si está sobrecargado o no
            int isOverload;
            if (overloaded == true) {
                isOverload = 1;
            } else {
                isOverload = 0;
            }

            // imprimimos los resultados del nodo, formateando la salida para que quede alineada
            printf("%-10s %10.2f %10d\n", nodes[i].nodeName, avg, isOverload);
        }

        // ejercicio 7
        // imprimimos el consumo total del sectorseleccionado
        printf("\nTotal consumption sector %s = %.2f kW\n", getSectorName(selectedSector), totalSectorConsumption);
            
    } else {
        printf("UNABLE TO LOAD GRID DATA\n");   
    }
    
    return 0;
}

// Implementacion de funciones y acciones
// ejercicio 1, suma el consumo de todos los sectores de un nodo determinado
float sumConsumption(tGridNode node) {
    float sum = 0.0;
    int i;
    for (i = 0; i < SECTORS_PER_NODE; i++) {
        sum += node.sectorList[i].currentConsumption;
    }
    return sum; // devuelve la suma total
}

// ejercicio 2, calcula el consumo medio de un nodo determinado, usando la función anterior
// (se usa la funcion sumConsumption y se dividirá el numero total de sectores)
float avgConsumption(tGridNode node) {
    return sumConsumption(node) / (float)SECTORS_PER_NODE;
}

// ejercicio 3, determina si un nodo se encuentra en una situación de peligro por sobrecarga
// calcula si el umbral maximo permitido de 500kW (overload_total) se ha superado 
// o si alguno de los sectores del nodo supera el umbral de 150kW (overload_sector)
bool isOverloaded(tGridNode node) {
    bool overloaded = false;
    int i;
    if (sumConsumption(node) > OVERLOAD_TOTAL) {
        overloaded = true;
    } else {
        for (i = 0; i < SECTORS_PER_NODE; i++) {
            if (node.sectorList[i].currentConsumption > OVERLOAD_SECTOR) {
                overloaded = true;
            }
        }
    }
    return overloaded;
}

// ejercicio 4, calcula el consumo de un nodo para un sector determinado
float consumptionPerSector(tGridNode node, tSectorType sector) {
    float cons = 0.0;
    int i;
    for (i = 0; i < SECTORS_PER_NODE; i++) {
        if (node.sectorList[i].sector == sector) {
            cons = node.sectorList[i].currentConsumption;
        }
    }
    return cons;
}

// ejercicio 7, 
char* getSectorName(tSectorType sector){
    char* sectorName;
    // convierte el valor del enum en una cadena de texto
    // usamos un switch para asignar el nombre segun el tipo de sector
    switch (sector) {
        case INDUSTRY:
            sectorName = "INDUSTRY";
            break;
        case RESIDENTIAL:
            sectorName = "RESIDENTIAL";
            break;
        case TRANSPORT:
            sectorName = "TRANSPORT";
            break;
        case SERVICES:
            sectorName = "SERVICES";
            break;
        case SANITARY:
            sectorName = "SANITARY";
            break;
        default:
            sectorName = "UNKNOWN";
            break;
    }
    
    return sectorName;
}
// predefinido: carga los datos del archivo, guardando la información en el vector de nodos (punteros?)
void loadGridDataFromFile(const char* filename, tGridNode nodes[], int* nodeCount, bool* isRead) {
    FILE* fin = NULL;
    char line[MAX_LINE], buffer[MAX_LINE];
    tGridNode newNode;
    int i;
    unsigned int tempSec;
    float tempCons;

    if ((fin = fopen(filename, "r")) != NULL) {
        *nodeCount = 0;
        while (fgets(line, MAX_LINE - 1, fin) && *nodeCount < MAX_NODES) {
            if (strlen(line) > 1) {
                sscanf(line, "%s %[^\n]s", newNode.nodeName, buffer);
                for (i = 0; i < SECTORS_PER_NODE; i++) {
                    sscanf(buffer, "%u %f %[^\n]s", &tempSec, &tempCons, buffer);
                    newNode.sectorList[i].sector = (tSectorType)tempSec;
                    newNode.sectorList[i].currentConsumption = tempCons;
                }
                nodes[*nodeCount] = newNode;
                (*nodeCount)++;
            }
        }
        fclose(fin);
        *isRead = true;
    } else {
        *isRead = false;
    }
}
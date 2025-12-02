/*
Crea un programa que defina una estructura producto con: --
    char nombre[20]
    float precio
    int cantidad
Pida cuántos productos se registrarán--
Use memoria dinámica para almacenar los productos--
Tenga dos funciones:
    capturar_productos(producto *p, int n) --
    mostrar_inventario(producto *p, int n) --
Calcule y muestre:
    El valor total del inventario (sumatoria de precio * cantidad) --
    El producto más caro --
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//Estructura a rellenar.
typedef struct{ 
    char nombre[20];
    float precio;
    int cantidad;
}Productos;
//prototipos de funciones:
void capturar_productos(Productos *producto, int n);
void mostrar_inventario(Productos *producto, int n);

int main(){
    int n;
    printf("Ingresar cantidad de productos a registrar: ");scanf("%i", &n);getchar(); //Solicitamos cantidad de n productos y getchar para evitar bugs entre fgets y scanf
    Productos *producto = malloc(n * sizeof(*producto)); //Asignacion memoria dinamica
    //Validacion de memoria suficiente
    if(producto == NULL){
        printf("Error en reservar memoria.");
    }
    //Llamado a funciones
    capturar_productos(producto, n);
    mostrar_inventario(producto, n);

    free(producto); //Liberamos la memoria
    return 0;
}
//Registro de inventario
void capturar_productos(Productos *producto, int n){  
    int i;
    printf("REGISTRO DE INVENTARIO\n");
    printf("**********************\n\n");
    for(i = 0;i < n;i++){
        system("clear");
        printf("PRODUCTO[%i]\n", i + 1);
        printf("Ingresar Nombre: ");fgets(producto[i].nombre, sizeof(producto[i].nombre), stdin);
        producto[i].nombre[strcspn(producto[i].nombre, "\n")] = '\0';
        printf("Ingresar Precio: ");scanf("%f", &producto[i].precio);getchar();
        printf("Ingresar Cantidad: ");scanf("%i", &producto[i].cantidad);getchar();
    }
}
//Impresion de inventario
void mostrar_inventario(Productos *producto, int n){
    int i;
    float total=0, max_cost=0.0;
    char max_name[20];
    system("clear");
    printf("\tINVENTARIO\n");
    printf("\t**********\n\n");
    for(i = 0;i < n;i++){
        total = producto[i].precio * producto[i].cantidad; //Calculamos el valor total del inventario
        printf("Nombre: %s | Precio: %.2f | Cantidad: %i\nValor total en inventario: %.2f\n\n", producto[i].nombre, producto[i].precio, producto[i].cantidad, total);
        if(producto[i].precio > max_cost){ //Verificamos el producto con el mayor precio
            max_cost = producto[i].precio;
            strcpy(max_name, producto[i].nombre);
        }
    }
    printf("\nEl producto mas caro es '%s': %.2f\n", max_name, max_cost);
}
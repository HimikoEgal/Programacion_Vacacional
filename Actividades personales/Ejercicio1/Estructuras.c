/*
Crea un programa en C que:
    1.-Use una estructura llamada estudiante con: char nombre[30], int edad --
    2.-Pida al usuario cuántos estudiantes quiere registrar --
    3.-Reserve memoria dinámicamente para ese número de estudiantes --
    4.-Pida el nombre y la edad de cada estudiante --
    5.-Muestre la lista completa en pantalla --
(No se necesita doble puntero, solo un estudiante *)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char nombre[30];
    int edad;
}estudiante;

int main(){
    int n, i;

    printf("Ingresar estudiantes a registrar: ");scanf("%i", &n);//Registro de n estudiantes
    estudiante *alumno = malloc(n * sizeof(*alumno)); //Asignacion de memoria dinamica

    system("clear");
    printf("REGISTRO DE ESTUDIANTES\n");//Rellenado del arreglo
    printf("***********************\n\n");
    getchar();
    for(i=0;i<n;i++){
        printf("\nALUMNO [%i]", i + 1);
        printf("\nIngresar nombre: ");fgets(alumno[i].nombre, sizeof(alumno[i].nombre), stdin);
        printf("Ingresar edad: ");scanf("%i", &alumno[i].edad);
        getchar();
    }

    system("clear");
    printf("LISTA DE ALUMNOS\n"); //Impresion lista de alumnos
    printf("****************\n");
    for(i=0;i<n;i++){
        printf("\n%i.-Nombre: %s", i + 1, alumno[i].nombre);
        printf("%i.-Edad: %i\n", i + 1, alumno[i].edad);
    }

    return 0;
}

/*
Observaciones:

Siempre que se usa fgets y scanf el scanf va a tomar unicamente el numero que ingresas, pero
al momento de pulsar "Enter" para ingresar el valor, el lenguaje esta todo tonto y va a guardar ese
"Enter" como un salto de linea que se va a guardar en el fgets y por tanto no dejara escribir nada.

La forma facil de contrarestarlo es con: getchar() o *%i*c
*/
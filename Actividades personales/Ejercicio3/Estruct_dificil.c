/*
Crea un programa que:
    Defina una estructura libro con: --
    char titulo[40]
    char autor[30]
    int anio
Tenga un arreglo dinámico de libros que puede crecer--
Tenga cuatro funciones:
    agregar_libro(libro **L, int *n)--
    → debe usar realloc para aumentar el espacio en +1 libro.
    mostrar_libros(libro *L, int n)--
    buscar_libro_por_titulo(libro *L, int n, char *titulo)--
    eliminar_libro_por_indice(libro **L, int *n, int indice)--
    → también usando realloc para achicar el arreglo.
En main muestra un menú: --
    Agregar libro
    Mostrar libros
    Buscar libro
    Eliminar libro
    Salir
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char titulo[40];
    char autor[30];
    int  anio;
}Libros;

//Prototipos de memoria
void mostrar_libro(Libros *libro, int n);
void agregar_libro(Libros **libro, int *n);
void buscar_libro(Libros *libro, int n);
void eliminar_libro(Libros **libro, int *n);

int main(){
    int opt, n = 0;
    Libros *libro = malloc(n * sizeof(*libro));//Asignacion de memoria dinamica y comprobacion de memoria suficiente.
    if(libro == NULL){
        printf("Error al asignar memoria");
        return 1;
    }

//Menu principal generico
do{ 
    system("clear");   
    printf("LIBRERIA MENU\n");
    printf("*************\n");
    printf("Seleccione una opcion: \n");
    printf("1.-Agregar Libro.\n");
    printf("2.-Mostrar Libro.\n");
    printf("3.-Buscar Libro.\n");
    printf("4.-Eliminar Libro.\n");
    printf("5.-Salir.\n");
    scanf("%i", &opt);getchar();
    switch(opt){
        case 1: agregar_libro(&libro, &n); break;
        case 2: mostrar_libro(libro, n); break;
        case 3: buscar_libro(libro, n); break;
        case 4: eliminar_libro(&libro, &n); break;
        case 5: system("clear"); printf("Finalizando programa...\n"); break;
        default: printf("Seleccion invalida, pulse una tecla para volver a intentar.\n");getchar();
    }
}while(opt != 5);    

free(libro);//Liberamos la memoria memoria.
return 0;

}
//Funcion agregar libro
void agregar_libro(Libros **libro, int *n){
    system("clear");//Limpiamos pantalla
    (*n)++;//Incrementamos el valor de n (n = cantidad de libros registrados)
    *libro = realloc(*libro, (*n) * sizeof(**libro));//Reasignamos memoria
    printf("REGISTRO DE LIBROS\n");
    printf("******************\n");
    printf("Ingresar titulo: ");fgets((*libro)[(*n)-1].titulo, sizeof((*libro)[(*n)-1].titulo), stdin);
    (*libro)[(*n)-1].titulo[strcspn((*libro)[(*n)-1].titulo, "\n")] = '\0';//Limpiamos el salto de linea que se nos guarda en el arreglo.
    printf("Ingresar autor: ");fgets((*libro)[(*n)-1].autor, sizeof((*libro)[(*n)-1].autor), stdin);
    (*libro)[(*n)-1].autor[strcspn((*libro)[(*n)-1].autor, "\n")] = '\0';//Limpiamos el salto de linea que se nos guarda en el arreglo.
    printf("Ingresar anio: ");scanf("%i", &(*libro)[(*n)-1].anio);getchar();
    printf("\n\nRegistro completo, pulse una tecla para regresar al menu.");
    getchar();//Ponemos una pausa
}
//Funcion Mostrar libros
void mostrar_libro(Libros *libro, int n){
    int i;
    system("clear");
    if(n == 0){ //Comprobamos si hay libros registrados
        printf("Aun no has registrado libros.");
    }
    else{
    printf("INVENTARIO DE LIBROS\n");//Si hay libros se imprimen
    printf("********************\n\n");
    for(i=0;i<n;i++){
        printf("%i.-Libro: %s | autor: %s | anio: %i\n", i + 1, libro[i].titulo, libro[i].autor, libro[i].anio);
    }
    }
    getchar();//Pausa del programa
}
void buscar_libro(Libros *libro, int n){
    int i;
    char busqueda[40];//Generamos una variable para comparar
    system("clear");
    if(n == 0){//Nuevamente comprobancion de si hay libros
        printf("Aun no has registrado libros.");
    }
    else{
    printf("BUSQUEDA DE LIBROS\n");
    printf("******************\n");
    printf("\nIngresar titulo de libro: ");fgets(busqueda, sizeof(busqueda), stdin);//Guardamos el titulo en la variable nueva
    busqueda[strcspn(busqueda, "\n")] = '\0';//Eliminamos el salto de linea para evitar errores
    for(i=0;i<n;i++){//Recorremos el arreglo (Supongo que para listas complejas habra otra forma, pero para este programa chikito funciona)
    if(strcmp(busqueda, libro[i].titulo) == 0){//Comparamos: Si Busqueda es igual a algun titulo del arreglo
        system("clear");
        printf("Se ha encontrado la existencia del libro.\n");
        printf("Titulo: %s | Autor: %s | Anio: %i \n", libro[i].titulo, libro[i].autor, libro[i].anio);
    }
    else{//En caso de no existir notificar al usuario
        system("clear");
        printf("El libro no ha sido registrado.");
    }
    }
    }
    getchar();
}
//Funcion eliminar libro
void eliminar_libro(Libros **libro, int *n){
    int i, opt;
    system("clear");
    if(*n == 0){//Comprobacion de libros registrados
        printf("Aun no has registrado libros."); getchar();//Una pausa porque se me bugeaba xd
    }
    else{
    printf("ELIMINAR UN LIBRO\n");
    printf("*****************\n");
    for(i=0;i<*n;i++){//Imprimimos los libros en existencia
        printf("%i.-Libro: %s | autor: %s | anio: %i\n", i + 1, (*libro)[i].titulo, (*libro)[i].autor, (*libro)[i].anio);
    }
    printf("\nSeleccione el libro a eliminar: ");scanf("%i", &opt);
    opt--;//restamos 1 a opt para que se ajuste con la posicion real del arreglo (recordemos que comienza desde el cero)
    for(i=opt;i<*n;i++){
        (*libro)[i] = (*libro)[i+1];//Desplazamos los libros que se encuentren a partir del libro seleccionado por el usuario
    }
    (*n)--;//Reducimos n (numero de libros registrados)
    *libro = realloc(*libro, (*n) * sizeof(**libro));//Reasignamos la memoria
    printf("\n\nSe ha eliminado exitosamente el libro.");
    }
}

/*
Razonamiento para eliminar un libro:
    Mostrar el inventario.--
    Pedir que ingrese el libro que se va a eliminar.--
    Reasignar posicion de los libros que esten despues del libro eliminado.--
    Reasignar memoria.--
*/
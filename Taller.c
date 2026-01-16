#include <stdio.h>
#include <string.h>
 
typedef struct {
    char nombre[50];
    int edad;
} Persona;
 
void imprimirPersona(Persona *p) {
    fputs("Nombre: ", stdout);
    fputs(p->nombre, stdout);
    fputs("\n", stdout);
    printf("Edad: %d\n", p->edad);
}
 
int main() {
    FILE *archivo;
    Persona personas[2];
 
    archivo = fopen("personas.txt", "w");
    if (archivo == NULL) {
        perror("Error al abrir el archivo");
        return 1;
    }
 
    for (int i = 0; i < 2; i++) {
        fputs("Ingrese el nombre de la persona ", stdout);
        printf("%d: ", i + 1);
        fgets(personas[i].nombre, 50, stdin);
        personas[i].nombre[strcspn(personas[i].nombre, "\n")] = 0;
 
        fputs("Ingrese la edad de la persona ", stdout);
        printf("%d: ", i + 1);
        scanf("%d", &personas[i].edad);
        getchar();
    }
 
    for (int i = 0; i < 2; i++) {
        fprintf(archivo, "%s:%d\n",
                personas[i].nombre,
                personas[i].edad);
    }
 
    fclose(archivo);
    printf("\nArchivo creado correctamente usando fprintf.\n");
 
    archivo = fopen("personas.txt", "r");
    if (archivo == NULL) {
        perror("Error al leer el archivo");
        return 1;
    }
 
    printf("\nContenido del archivo:\n");
 
    while (fscanf(archivo, "%49[^:]:%d\n",
                  personas[0].nombre,
                  &personas[0].edad) == 2) {
 
        printf("%s:%d\n",
               personas[0].nombre,
               personas[0].edad);
    }
 
    fclose(archivo);
    return 0;
}
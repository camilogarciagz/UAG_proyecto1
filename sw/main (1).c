#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ESTUDIANTES 100
#define MAX_ASIGNATURAS 50
#define MAX_CALIFICACIONES 500

// ESTRUCTURAS

typedef struct {
    int matricula;
    char nombre[50];
    char grupo[20];
} Estudiante;

typedef struct {
    int clave;
    char nombre[50];
} Asignatura;

typedef struct {
    int matricula;
    int clave;
    float calificacion;
} Calificacion;

// VARIABLES GLOBALES

Estudiante estudiantes[MAX_ESTUDIANTES];
Asignatura asignaturas[MAX_ASIGNATURAS];
Calificacion calificaciones[MAX_CALIFICACIONES];

int totalEstudiantes = 0;
int totalAsignaturas = 0;
int totalCalificaciones = 0;

// BUSCAR ESTUDIANTE

int buscarEstudiante(int matricula) {
    for (int i = 0; i < totalEstudiantes; i++) {
        if (estudiantes[i].matricula == matricula)
            return i;
    }
    return -1;
}

// BUSCAR ASIGNATURA

int buscarAsignatura(int clave) {
    for (int i = 0; i < totalAsignaturas; i++) {
        if (asignaturas[i].clave == clave)
            return i;
    }
    return -1;
}

// REGISTRAR ESTUDIANTE

void registrarEstudiante() {
    int matricula;

    if (totalEstudiantes >= MAX_ESTUDIANTES) {
        printf("Limite de estudiantes alcanzado.\n");
        return;
    }

    printf("\n--- REGISTRAR ESTUDIANTE ---\n");
    printf("Matricula: ");

    if (scanf("%d", &matricula) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    if (buscarEstudiante(matricula) != -1) {
        printf("La matricula ya existe.\n");
        return;
    }

    estudiantes[totalEstudiantes].matricula = matricula;

    printf("Nombre: ");
    scanf(" %49[^\n]", estudiantes[totalEstudiantes].nombre);

    printf("Grupo: ");
    scanf(" %19[^\n]", estudiantes[totalEstudiantes].grupo);

    totalEstudiantes++;

    printf("Estudiante registrado correctamente.\n");
}

// REGISTRAR ASIGNATURA

void registrarAsignatura() {
    int clave;

    if (totalAsignaturas >= MAX_ASIGNATURAS) {
        printf("Limite de asignaturas alcanzado.\n");
        return;
    }

    printf("\n--- REGISTRAR ASIGNATURA ---\n");
    printf("Clave: ");

    if (scanf("%d", &clave) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    if (buscarAsignatura(clave) != -1) {
        printf("La clave ya existe.\n");
        return;
    }

    asignaturas[totalAsignaturas].clave = clave;

    printf("Nombre de asignatura: ");
    scanf(" %49[^\n]", asignaturas[totalAsignaturas].nombre);

    totalAsignaturas++;

    printf("Asignatura registrada correctamente.\n");
}

// CAPTURAR CALIFICACION

void capturarCalificacion() {
    int matricula, clave;
    float nota;

    if (totalCalificaciones >= MAX_CALIFICACIONES) {
        printf("Limite de calificaciones alcanzado.\n");
        return;
    }

    printf("\n--- CAPTURAR CALIFICACION ---\n");

    printf("Matricula del estudiante: ");
    if (scanf("%d", &matricula) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    if (buscarEstudiante(matricula) == -1) {
        printf("Estudiante no encontrado.\n");
        return;
    }

    printf("Clave de asignatura: ");
    if (scanf("%d", &clave) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    if (buscarAsignatura(clave) == -1) {
        printf("Asignatura no encontrada.\n");
        return;
    }

    printf("Calificacion (0-100): ");
    if (scanf("%f", &nota) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    if (nota < 0 || nota > 100) {
        printf("La calificacion debe estar entre 0 y 100.\n");
        return;
    }

    calificaciones[totalCalificaciones].matricula = matricula;
    calificaciones[totalCalificaciones].clave = clave;
    calificaciones[totalCalificaciones].calificacion = nota;

    totalCalificaciones++;

    printf("Calificacion registrada correctamente.\n");
}

// CORREGIR CALIFICACION

void corregirCalificacion() {
    int matricula, clave;
    float nota;

    printf("\n--- CORREGIR CALIFICACION ---\n");

    printf("Matricula: ");
    if (scanf("%d", &matricula) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    printf("Clave de asignatura: ");
    if (scanf("%d", &clave) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    for (int i = 0; i < totalCalificaciones; i++) {
        if (calificaciones[i].matricula == matricula &&
            calificaciones[i].clave == clave) {

            printf("Calificacion actual: %.2f\n",
                   calificaciones[i].calificacion);

            printf("Nueva calificacion: ");
            if (scanf("%f", &nota) != 1) {
                printf("Dato invalido.\n");
                return;
            }

            if (nota < 0 || nota > 100) {
                printf("Calificacion invalida.\n");
                return;
            }

            calificaciones[i].calificacion = nota;

            printf("Calificacion corregida correctamente.\n");
            return;
        }
    }

    printf("Calificacion no encontrada.\n");
}

// MOSTRAR CALIFICACIONES

void mostrarCalificaciones(int matricula) {
    int contador = 0;

    printf("\n--- CALIFICACIONES ---\n");

    for (int i = 0; i < totalCalificaciones; i++) {
        if (calificaciones[i].matricula == matricula) {
            int pos = buscarAsignatura(calificaciones[i].clave);

            if (pos != -1) {
                printf("%s: %.2f\n",
                       asignaturas[pos].nombre,
                       calificaciones[i].calificacion);
                contador++;
            }
        }
    }

    if (contador == 0)
        printf("Sin calificaciones.\n");
}

// CALCULAR PROMEDIO

void promedioEstudiante(int matricula) {
    float suma = 0;
    int contador = 0;

    for (int i = 0; i < totalCalificaciones; i++) {
        if (calificaciones[i].matricula == matricula) {
            suma += calificaciones[i].calificacion;
            contador++;
        }
    }

    if (contador == 0) {
        printf("Sin calificaciones.\n");
        return;
    }

    float promedio = suma / contador;

    printf("Promedio: %.2f\n", promedio);

    if (promedio < 70)
        printf("Estado: REQUIERE APOYO\n");
    else
        printf("Estado: Rendimiento satisfactorio\n");
}

// CONSULTAR ESTUDIANTE

void consultarEstudiante() {
    int matricula;

    printf("\n--- CONSULTAR ESTUDIANTE ---\n");
    printf("Matricula: ");

    if (scanf("%d", &matricula) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    int pos = buscarEstudiante(matricula);

    if (pos == -1) {
        printf("Estudiante no encontrado.\n");
        return;
    }

    printf("\nNombre: %s\n", estudiantes[pos].nombre);
    printf("Matricula: %d\n", estudiantes[pos].matricula);
    printf("Grupo: %s\n", estudiantes[pos].grupo);

    mostrarCalificaciones(matricula);
    promedioEstudiante(matricula);
}

// REPORTE POR ASIGNATURA

void reporteAsignatura() {
    int clave;
    float suma = 0;
    int contador = 0;

    printf("\n--- REPORTE POR ASIGNATURA ---\n");
    printf("Clave: ");

    if (scanf("%d", &clave) != 1) {
        printf("Dato invalido.\n");
        return;
    }

    int pos = buscarAsignatura(clave);

    if (pos == -1) {
        printf("Asignatura no encontrada.\n");
        return;
    }

    printf("\nAsignatura: %s\n", asignaturas[pos].nombre);

    for (int i = 0; i < totalCalificaciones; i++) {
        if (calificaciones[i].clave == clave) {
            int alumno = buscarEstudiante(calificaciones[i].matricula);

            if (alumno != -1) {
                printf("%s - %s: %.2f\n",
                       estudiantes[alumno].nombre,
                       estudiantes[alumno].grupo,
                       calificaciones[i].calificacion);

                suma += calificaciones[i].calificacion;
                contador++;
            }
        }
    }

    if (contador == 0)
        printf("Sin calificaciones.\n");
    else
        printf("Promedio de asignatura: %.2f\n", suma / contador);
}

// REPORTE POR GRUPO

void reporteGrupo() {
    char grupo[20];
    float suma = 0;
    int contador = 0;

    printf("\n--- REPORTE POR GRUPO ---\n");
    printf("Grupo: ");
    scanf(" %19[^\n]", grupo);

    int encontrado = 0;

    for (int i = 0; i < totalEstudiantes; i++) {
        if (strcmp(estudiantes[i].grupo, grupo) == 0) {
            encontrado = 1;

            printf("\nEstudiante: %s\n", estudiantes[i].nombre);

            promedioEstudiante(estudiantes[i].matricula);

            for (int j = 0; j < totalCalificaciones; j++) {
                if (calificaciones[j].matricula ==
                    estudiantes[i].matricula) {

                    suma += calificaciones[j].calificacion;
                    contador++;
                }
            }
        }
    }

    if (!encontrado) {
        printf("No hay estudiantes registrados en ese grupo.\n");
    } else if (contador == 0) {
        printf("Sin calificaciones en el grupo.\n");
    } else {
        printf("\nPromedio general del grupo: %.2f\n",
               suma / contador);
    }
}

// MENU PRINCIPAL

int main() {
    int opcion;

    do {
        printf("\n====================================\n");
        printf(" ANALIZADOR DE RENDIMIENTO ACADEMICO\n");
        printf("====================================\n");

        printf("1. Registrar estudiante\n");
        printf("2. Registrar asignatura\n");
        printf("3. Capturar calificacion\n");
        printf("4. Corregir calificacion\n");
        printf("5. Consultar estudiante\n");
        printf("6. Reporte por asignatura\n");
        printf("7. Reporte por grupo\n");
        printf("8. Salir\n");

        printf("\nSeleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n");
            return 1;
        }

        switch (opcion) {
            case 1:
                registrarEstudiante();
                break;

            case 2:
                registrarAsignatura();
                break;

            case 3:
                capturarCalificacion();
                break;

            case 4:
                corregirCalificacion();
                break;

            case 5:
                consultarEstudiante();
                break;

            case 6:
                reporteAsignatura();
                break;

            case 7:
                reporteGrupo();
                break;

            case 8:
                printf("Saliendo del sistema...\n");
                break;

            default:
                printf("Opcion no valida.\n");
        }

    } while (opcion != 8);

    return 0;
}

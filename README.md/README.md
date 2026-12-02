# Analizador de Rendimiento Académico

Programa de consola desarrollado en lenguaje C para registrar estudiantes y asignaturas, capturar y corregir calificaciones, consultar historiales y promedios, y generar reportes por grupo, asignatura y bajo rendimiento.

## Integrante
- Camilo Rubén García Gómez

## Estructura
- `doc/`: SRS y documento de diseño de software.
- `sw/src/`: contiene `main.c`.
- `sw/include/`: contiene archivos de encabezado `.h` e implementaciones `.c`.

## Compilación
Desde la carpeta `sw`:

```bash
gcc -std=c11 -Wall -Wextra -Iinclude src/main.c include/*.c -o analizador
```

Ejecuta `./analizador` (en Windows: `analizador.exe`).

## Almacenamiento
La opción de guardar genera `estudiantes.csv`, `asignaturas.csv` y `calificaciones.csv` en la carpeta desde la que se ejecuta el programa. Para esta versión, captura nombres y grupos sin comas.

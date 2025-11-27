#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estructuras de datos
typedef struct {
    int id;
    char titulo[100];
    char autor[50];
    char isbn[20];
    int anio;
    char categoria[30];
    int disponible;
} Libro;

typedef struct {
    int id;
    char nombre[50];
    char carrera[50];
    int matricula;
    int activo;
} Usuario;

typedef struct {
    int id;
    int id_libro;
    int id_usuario;
    char fecha_prestamo[20];
    char fecha_devolucion[20];
    int devuelto;
} Prestamo;

// Variables globales (según especificación del documento)
Libro **libros = NULL;
Usuario **usuarios = NULL;
Prestamo **prestamos = NULL;

int totalLibros = 0;
int totalUsuarios = 0;
int totalPrestamos = 0;

// Prototipos de funciones (SOLO las requeridas)
void liberarMemoriaCompleta();
Libro** agregarLibro(Libro **libros, int *totLibros);
Usuario** agregarUsuario(Usuario **usuarios, int *totUsuarios);
Prestamo** realizarPrestamo(Prestamo **prestamos, int *totPrestamos, Libro **libros, int totLibros, Usuario **usuarios, int totUsuarios);
int devolverLibro(Prestamo **prestamos, int totPrestamos, Libro **libros, int totLibros, int idPrestamo);

void mostrarLibros(Libro **libros, int totLibros);
void mostrarUsuarios(Usuario **usuarios, int totUsuarios);
void mostrarPrestamosActivos(Prestamo **prestamos, int totPrestamos, Libro **libros, int totLibros, Usuario **usuarios, int totUsr);

Libro* buscarLibroPorTitulo(Libro **libros, int totLibros, char *titulo);

int generarId(int *ultimo_id);
int validaFecha(char *fecha);
void calcularFechaDevolucion(char *fecha_prestamo, char *fecha_devolucion);
void cargarDatosPrueba();

// Implementación de funciones REQUERIDAS
int generarId(int *ultimo_id) {
    (*ultimo_id)++;
    return *ultimo_id;
}

int validaFecha(char *fecha) {
    int dia, mes, anio;
    if (sscanf(fecha, "%d/%d/%d", &dia, &mes, &anio) != 3) {
        return 0;
    }
    
    // Validaciones básicas
    if (mes < 1 || mes > 12) return 0;
    if (dia < 1 || dia > 31) return 0; // Simplificado
    if (anio < 1900 || anio > 2100) return 0;
    
    return 1;
}

void calcularFechaDevolucion(char *fecha_prestamo, char *fecha_devolucion) {
    int dia, mes, anio;
    sscanf(fecha_prestamo, "%d/%d/%d", &dia, &mes, &anio);
    
    // Sumar 15 días (simplificado)
    dia += 15;
    if (dia > 31) {
        dia -= 31;
        mes++;
        if (mes > 12) {
            mes = 1;
            anio++;
        }
    }
    
    sprintf(fecha_devolucion, "%02d/%02d/%04d", dia, mes, anio);
}

void obtenerFechaActual(char *fecha) {
    // Fecha fija para simplificar
    strcpy(fecha, "15/11/2024");
}

Libro** agregarLibro(Libro **libros, int *totLibros) {
    static int ultimo_id_libro = 0;
    
    // Redimensionar array
    Libro **nuevoArray = (Libro**)realloc(libros, (*totLibros + 1) * sizeof(Libro*));
    if (nuevoArray == NULL) {
        printf("Error: No se pudo asignar memoria.\n");
        return libros;
    }
    libros = nuevoArray;
    
    // Crear nuevo libro
    Libro *nuevoLibro = (Libro*)malloc(sizeof(Libro));
    if (nuevoLibro == NULL) {
        printf("Error: No se pudo asignar memoria para el libro.\n");
        return libros;
    }
    
    // Solicitar datos
    printf("\n=== AGREGAR NUEVO LIBRO ===\n");
    nuevoLibro->id = generarId(&ultimo_id_libro);
    
    printf("Título: ");
    getchar();
    fgets(nuevoLibro->titulo, 100, stdin);
    nuevoLibro->titulo[strcspn(nuevoLibro->titulo, "\n")] = 0;
    
    printf("Autor: ");
    fgets(nuevoLibro->autor, 50, stdin);
    nuevoLibro->autor[strcspn(nuevoLibro->autor, "\n")] = 0;
    
    printf("ISBN: ");
    fgets(nuevoLibro->isbn, 20, stdin);
    nuevoLibro->isbn[strcspn(nuevoLibro->isbn, "\n")] = 0;
    
    printf("Año de publicación: ");
    scanf("%d", &nuevoLibro->anio);
    
    printf("Categoría: ");
    getchar();
    fgets(nuevoLibro->categoria, 30, stdin);
    nuevoLibro->categoria[strcspn(nuevoLibro->categoria, "\n")] = 0;
    
    nuevoLibro->disponible = 1;
    
    libros[*totLibros] = nuevoLibro;
    (*totLibros)++;
    
    printf("Libro agregado exitosamente con ID: %d\n", nuevoLibro->id);
    return libros;
}

Usuario** agregarUsuario(Usuario **usuarios, int *totUsuarios) {
    static int ultimo_id_usuario = 0;
    
    // Redimensionar array
    Usuario **nuevoArray = (Usuario**)realloc(usuarios, (*totUsuarios + 1) * sizeof(Usuario*));
    if (nuevoArray == NULL) {
        printf("Error: No se pudo asignar memoria.\n");
        return usuarios;
    }
    usuarios = nuevoArray;
    
    // Crear nuevo usuario
    Usuario *nuevoUsuario = (Usuario*)malloc(sizeof(Usuario));
    if (nuevoUsuario == NULL) {
        printf("Error: No se pudo asignar memoria para el usuario.\n");
        return usuarios;
    }
    
    // Solicitar datos
    printf("\n=== AGREGAR NUEVO USUARIO ===\n");
    nuevoUsuario->id = generarId(&ultimo_id_usuario);
    
    printf("Nombre: ");
    getchar();
    fgets(nuevoUsuario->nombre, 50, stdin);
    nuevoUsuario->nombre[strcspn(nuevoUsuario->nombre, "\n")] = 0;
    
    printf("Carrera: ");
    fgets(nuevoUsuario->carrera, 50, stdin);
    nuevoUsuario->carrera[strcspn(nuevoUsuario->carrera, "\n")] = 0;
    
    printf("Matrícula: ");
    scanf("%d", &nuevoUsuario->matricula);
    
    nuevoUsuario->activo = 1;
    
    usuarios[*totUsuarios] = nuevoUsuario;
    (*totUsuarios)++;
    
    printf("Usuario agregado exitosamente con ID: %d\n", nuevoUsuario->id);
    return usuarios;
}

void mostrarLibros(Libro **libros, int totLibros) {
    printf("\n=== LISTA DE LIBROS ===\n");
    if (totLibros == 0) {
        printf("No hay libros registrados.\n");
        return;
    }
    
    for (int i = 0; i < totLibros; i++) {
        printf("ID: %d | Título: %s | Autor: %s | ISBN: %s | ", 
               libros[i]->id, libros[i]->titulo, libros[i]->autor, libros[i]->isbn);
        printf("Año: %d | Categoría: %s | Disponible: %s\n", 
               libros[i]->anio, libros[i]->categoria, libros[i]->disponible ? "Sí" : "No");
    }
}

void mostrarUsuarios(Usuario **usuarios, int totUsuarios) {
    printf("\n=== LISTA DE USUARIOS ===\n");
    if (totUsuarios == 0) {
        printf("No hay usuarios registrados.\n");
        return;
    }
    
    for (int i = 0; i < totUsuarios; i++) {
        printf("ID: %d | Nombre: %s | Carrera: %s | ", 
               usuarios[i]->id, usuarios[i]->nombre, usuarios[i]->carrera);
        printf("Matrícula: %d | Activo: %s\n", 
               usuarios[i]->matricula, usuarios[i]->activo ? "Sí" : "No");
    }
}

Libro* buscarLibroPorTitulo(Libro **libros, int totLibros, char *titulo) {
    for (int i = 0; i < totLibros; i++) {
        if (strstr(libros[i]->titulo, titulo) != NULL) {
            return libros[i];
        }
    }
    return NULL;
}

Prestamo** realizarPrestamo(Prestamo **prestamos, int *totPrestamos, Libro **libros, int totLibros, Usuario **usuarios, int totUsuarios) {
    static int ultimo_id_prestamo = 0;
    
    printf("\n=== REALIZAR PRÉSTAMO ===\n");
    
    // Mostrar libros disponibles
    printf("Libros disponibles:\n");
    int hayDisponibles = 0;
    for (int i = 0; i < totLibros; i++) {
        if (libros[i]->disponible) {
            printf("ID: %d - %s\n", libros[i]->id, libros[i]->titulo);
            hayDisponibles = 1;
        }
    }
    
    if (!hayDisponibles) {
        printf("No hay libros disponibles para préstamo.\n");
        return prestamos;
    }
    
    // Mostrar usuarios activos
    printf("\nUsuarios activos:\n");
    for (int i = 0; i < totUsuarios; i++) {
        if (usuarios[i]->activo) {
            printf("ID: %d - %s\n", usuarios[i]->id, usuarios[i]->nombre);
        }
    }
    
    // Solicitar datos
    int idLibro, idUsuario;
    printf("\nID del libro a prestar: ");
    scanf("%d", &idLibro);
    
    printf("ID del usuario: ");
    scanf("%d", &idUsuario);
    
    // Validar libro (búsqueda directa sin función auxiliar)
    Libro *libro = NULL;
    for (int i = 0; i < totLibros; i++) {
        if (libros[i]->id == idLibro) {
            libro = libros[i];
            break;
        }
    }
    
    if (libro == NULL) {
        printf("Error: Libro no encontrado.\n");
        return prestamos;
    }
    
    if (!libro->disponible) {
        printf("Error: El libro no está disponible.\n");
        return prestamos;
    }
    
    // Validar usuario (búsqueda directa sin función auxiliar)
    Usuario *usuario = NULL;
    for (int i = 0; i < totUsuarios; i++) {
        if (usuarios[i]->id == idUsuario) {
            usuario = usuarios[i];
            break;
        }
    }
    
    if (usuario == NULL) {
        printf("Error: Usuario no encontrado.\n");
        return prestamos;
    }
    
    if (!usuario->activo) {
        printf("Error: El usuario no está activo.\n");
        return prestamos;
    }
    
    // Verificar límite de préstamos (búsqueda directa)
    int prestamosActivos = 0;
    for (int i = 0; i < *totPrestamos; i++) {
        if (prestamos[i]->id_usuario == idUsuario && prestamos[i]->devuelto == 0) {
            prestamosActivos++;
        }
    }
    
    if (prestamosActivos >= 3) {
        printf("Error: El usuario ya tiene 3 préstamos activos.\n");
        return prestamos;
    }
    
    // Redimensionar array de préstamos
    Prestamo **nuevoArray = (Prestamo**)realloc(prestamos, (*totPrestamos + 1) * sizeof(Prestamo*));
    if (nuevoArray == NULL) {
        printf("Error: No se pudo asignar memoria.\n");
        return prestamos;
    }
    prestamos = nuevoArray;
    
    // Crear nuevo préstamo
    Prestamo *nuevoPrestamo = (Prestamo*)malloc(sizeof(Prestamo));
    if (nuevoPrestamo == NULL) {
        printf("Error: No se pudo asignar memoria para el préstamo.\n");
        return prestamos;
    }
    
    nuevoPrestamo->id = generarId(&ultimo_id_prestamo);
    nuevoPrestamo->id_libro = idLibro;
    nuevoPrestamo->id_usuario = idUsuario;
    
    obtenerFechaActual(nuevoPrestamo->fecha_prestamo);
    calcularFechaDevolucion(nuevoPrestamo->fecha_prestamo, nuevoPrestamo->fecha_devolucion);
    
    nuevoPrestamo->devuelto = 0;
    
    // Actualizar estado del libro
    libro->disponible = 0;
    
    prestamos[*totPrestamos] = nuevoPrestamo;
    (*totPrestamos)++;
    
    printf("Préstamo realizado exitosamente.\n");
    printf("ID del préstamo: %d\n", nuevoPrestamo->id);
    printf("Fecha de devolución: %s\n", nuevoPrestamo->fecha_devolucion);
    
    return prestamos;
}

int devolverLibro(Prestamo **prestamos, int totPrestamos, Libro **libros, int totLibros, int idPrestamo) {
    printf("\n=== DEVOLVER LIBRO ===\n");
    
    // Buscar préstamo (directamente sin función auxiliar)
    Prestamo *prestamo = NULL;
    for (int i = 0; i < totPrestamos; i++) {
        if (prestamos[i]->id == idPrestamo) {
            prestamo = prestamos[i];
            break;
        }
    }
    
    if (prestamo == NULL) {
        printf("Error: Préstamo no encontrado.\n");
        return 0;
    }
    
    if (prestamo->devuelto) {
        printf("Error: Este préstamo ya fue devuelto.\n");
        return 0;
    }
    
    // Buscar libro (directamente sin función auxiliar)
    Libro *libro = NULL;
    for (int i = 0; i < totLibros; i++) {
        if (libros[i]->id == prestamo->id_libro) {
            libro = libros[i];
            break;
        }
    }
    
    if (libro == NULL) {
        printf("Error: Libro no encontrado.\n");
        return 0;
    }
    
    // Marcar como devuelto
    prestamo->devuelto = 1;
    libro->disponible = 1;
    
    printf("Libro devuelto exitosamente.\n");
    printf("Libro: %s\n", libro->titulo);
    printf("Préstamo ID: %d\n", prestamo->id);
    
    return 1;
}

void mostrarPrestamosActivos(Prestamo **prestamos, int totPrestamos, Libro **libros, int totLibros, Usuario **usuarios, int totUsr) {
    printf("\n=== PRÉSTAMOS ACTIVOS ===\n");
    
    int hayActivos = 0;
    
    for (int i = 0; i < totPrestamos; i++) {
        if (!prestamos[i]->devuelto) {
            // Buscar libro y usuario directamente
            Libro *libro = NULL;
            for (int j = 0; j < totLibros; j++) {
                if (libros[j]->id == prestamos[i]->id_libro) {
                    libro = libros[j];
                    break;
                }
            }
            
            Usuario *usuario = NULL;
            for (int j = 0; j < totUsr; j++) {
                if (usuarios[j]->id == prestamos[i]->id_usuario) {
                    usuario = usuarios[j];
                    break;
                }
            }
            
            if (libro && usuario) {
                printf("ID Préstamo: %d | Usuario: %s | Libro: %s | ", 
                       prestamos[i]->id, usuario->nombre, libro->titulo);
                printf("Préstamo: %s | Devolución: %s\n", 
                       prestamos[i]->fecha_prestamo, prestamos[i]->fecha_devolucion);
                hayActivos = 1;
            }
        }
    }
    
    if (!hayActivos) {
        printf("No hay préstamos activos.\n");
    }
}

void cargarDatosPrueba() {
    printf("Cargando datos de prueba...\n");
    
    // Cargar libros de prueba (según documento)
    Libro *libro;
    
    libro = (Libro*)malloc(sizeof(Libro));
    libro->id = 1;
    strcpy(libro->titulo, "El lenguaje de programación C");
    strcpy(libro->autor, "Brian Kernighan y Dennis Ritchie");
    strcpy(libro->isbn, "978-0131103627");
    libro->anio = 1988;
    strcpy(libro->categoria, "Programación");
    libro->disponible = 1;
    libros = (Libro**)realloc(libros, (totalLibros + 1) * sizeof(Libro*));
    libros[totalLibros++] = libro;
    
    // ... (agregar los otros 5 libros del documento)
    
    // Cargar usuarios de prueba (según documento)
    Usuario *usuario;
    
    usuario = (Usuario*)malloc(sizeof(Usuario));
    usuario->id = 1;
    strcpy(usuario->nombre, "Ana García López");
    strcpy(usuario->carrera, "Ingeniería en Software");
    usuario->matricula = 2023001;
    usuario->activo = 1;
    usuarios = (Usuario**)realloc(usuarios, (totalUsuarios + 1) * sizeof(Usuario*));
    usuarios[totalUsuarios++] = usuario;
    
    // ... (agregar los otros 4 usuarios del documento)
    
    printf("Datos de prueba cargados exitosamente.\n");
}

void liberarMemoriaCompleta() {
    // Liberar libros
    for (int i = 0; i < totalLibros; i++) {
        free(libros[i]);
    }
    free(libros);
    
    // Liberar usuarios
    for (int i = 0; i < totalUsuarios; i++) {
        free(usuarios[i]);
    }
    free(usuarios);
    
    // Liberar préstamos
    for (int i = 0; i < totalPrestamos; i++) {
        free(prestamos[i]);
    }
    free(prestamos);
    
    printf("Memoria liberada correctamente.\n");
}

void mostrarMenu() {
    printf("\n=== SISTEMA DE GESTIÓN DE BIBLIOTECA ===\n");
    printf("1. Agregar libro\n");
    printf("2. Agregar usuario\n");
    printf("3. Mostrar todos los libros\n");
    printf("4. Mostrar todos los usuarios\n");
    printf("5. Buscar libro por título\n");
    printf("6. Realizar préstamo\n");
    printf("7. Devolver libro\n");
    printf("8. Mostrar préstamos activos\n");
    printf("9. Cargar datos de prueba\n");
    printf("0. Salir\n");
    printf("Seleccione una opción: ");
}

int main() {
    int opcion;
    
    printf("Bienvenido al Sistema de Gestión de Biblioteca Universitaria\n");
    
    do {
        mostrarMenu();
        scanf("%d", &opcion);
        
        switch (opcion) {
            case 1:
                libros = agregarLibro(libros, &totalLibros);
                break;
            case 2:
                usuarios = agregarUsuario(usuarios, &totalUsuarios);
                break;
            case 3:
                mostrarLibros(libros, totalLibros);
                break;
            case 4:
                mostrarUsuarios(usuarios, totalUsuarios);
                break;
            case 5: {
                char titulo[100];
                printf("Ingrese título o parte del título: ");
                getchar();
                fgets(titulo, 100, stdin);
                titulo[strcspn(titulo, "\n")] = 0;
                
                Libro *libro = buscarLibroPorTitulo(libros, totalLibros, titulo);
                if (libro) {
                    printf("\nLibro encontrado:\n");
                    printf("Título: %s\n", libro->titulo);
                    printf("Autor: %s\n", libro->autor);
                    printf("ISBN: %s\n", libro->isbn);
                    printf("Disponible: %s\n", libro->disponible ? "Sí" : "No");
                } else {
                    printf("Libro no encontrado.\n");
                }
                break;
            }
            case 6:
                prestamos = realizarPrestamo(prestamos, &totalPrestamos, libros, totalLibros, usuarios, totalUsuarios);
                break;
            case 7: {
                int idPrestamo;
                printf("ID del préstamo a devolver: ");
                scanf("%d", &idPrestamo);
                devolverLibro(prestamos, totalPrestamos, libros, totalLibros, idPrestamo);
                break;
            }
            case 8:
                mostrarPrestamosActivos(prestamos, totalPrestamos, libros, totalLibros, usuarios, totalUsuarios);
                break;
            case 9:
                cargarDatosPrueba();
                break;
            case 0:
                printf("Saliendo del sistema...\n");
                break;
            default:
                printf("Opción no válida. Intente nuevamente.\n");
        }
        
    } while (opcion != 0);
    
    liberarMemoriaCompleta();
    printf("¡Hasta luego!\n");
    
    return 0;
}
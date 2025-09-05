#ifndef TICKET_H
#define TICKET_H

#include <time.h>

/* Prioridades admitidas */
typedef enum {
    PRIORIDAD_ALTA = 0,
    PRIORIDAD_MEDIA = 1,
    PRIORIDAD_BAJA = 2
} Prioridad;

/* Estructura principal del ticket */
typedef struct Ticket {
    int id;               /* Identificador único */
    char *descripcion;    /* Copia en heap del texto ingresado */
    Prioridad prioridad;  /* Por defecto: PRIORIDAD_BAJA */
    time_t creado_en;     /* Hora de registro (time(NULL)) */
} Ticket;

/* Crea un ticket en heap. Prioridad inicial: BAJA. Devuelve NULL si falta memoria. */
Ticket* ticket_crear(int id, const char* descripcion);

/* Libera memoria (incluye la descripcion) */
void ticket_destruir(Ticket* t);

/* "ALTO", "MEDIO", "BAJO" (punteros estáticos de solo lectura) */
const char* prioridad_str(Prioridad p);

/* Cambia la prioridad del ticket (no altera la hora de creación) */
void ticket_cambiar_prioridad(Ticket* t, Prioridad nueva);

/* Convierte texto a prioridad (case-insensitive; acepta "alto/alta/a", "medio/media/m", "bajo/baja/b").
   Devuelve 1 si ok y escribe en *out; 0 si inválida. */
int prioridad_desde_texto(const char* s, Prioridad* out);

/* Imprime una línea: [PRIO] ID=... | yyyy-mm-dd HH:MM:SS | "desc" */
void ticket_imprimir_linea(const Ticket* t);

/* Imprime detalle multilínea (ID, Prioridad, Registro, Descripción) */
void ticket_imprimir_detalle(const Ticket* t);

#endif /* TICKET_H */


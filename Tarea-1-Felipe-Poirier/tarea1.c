
#include "TDAS/list.h"  
#include "list.h"        
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- Helpers de consola (estándar) --- */
static void limpiarPantalla(void) {
    /* ANSI escape: limpia y vuelve al tope; si no te gusta, comenta esta línea */
    printf("\033[2J\033[H");
    fflush(stdout);
}
static void presioneTeclaParaContinuar(void) {
    printf("\nPresione ENTER para continuar...");
    int c;
    /* limpiar cualquier \n pendiente y esperar otro \n */
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* Lectura segura de línea (sin \n final) */
static int leer_linea(char *buf, size_t n) {
    if (!fgets(buf, (int)n, stdin)) return 0;
    size_t L = strlen(buf);
    if (L && buf[L-1] == '\n') buf[L-1] = '\0';
    return 1;
}

/* --- Menú principal --- */
static void mostrarMenuPrincipal(void) {
    limpiarPantalla();
    puts("================================================================");
    puts("       Sistema de gestion de tickets de soporte tecnico         ");
    puts("================================================================");
    puts("1) Registrar ticket");
    puts("2) Mostrar lista de tickets pendientes");
    puts("3) Buscar ticket por ID");
    puts("4) Salir");
    printf("> ");
}

/* Inserta un Ticket* al final de la lista */
static void registrar_ticket(List *tickets) {
    char linea[512];
    int id;

    printf("ID: ");
    if (!leer_linea(linea, sizeof(linea))) { puts("[ERROR] Lectura"); return; }
    char *end=NULL;
    long v = strtol(linea, &end, 10);
    if (end == linea || *end != '\0') { puts("[ERROR] ID invalido"); return; }
    id = (int)v;

    /* Validar duplicado simple recorriendo la lista */
    for (void *it = list_first(tickets); it != NULL; it = list_next(tickets)) {
        Ticket *t = (Ticket*)it;
        if (t && t->id == id) {
            puts("[ERROR] Ya existe un ticket con ese ID.");
            return;
        }
    }

    char desc[256];
    printf("Descripcion: ");
    if (!leer_linea(desc, sizeof(desc))) { puts("[ERROR] Lectura"); return; }

    Ticket *t = ticket_crear(id, desc);
    if (!t) { puts("[ERROR] Memoria insuficiente"); return; }

    list_pushBack(tickets, t);  // guarda el puntero a Ticket
    printf("[OK] Ticket %d registrado con prioridad %s.\n", id, prioridad_str(t->prioridad));
}

/* Recorre y muestra en orden de insercion (FIFO).
   Nota: el enunciado pide ordenar por prioridad y FIFO dentro de cada nivel.
   Eso lo podemos hacer en la siguiente iteracion (usando 3 listas o PQueue);
   por ahora mostramos tal cual están en la List para que te compile sin errores. */
static void mostrar_pendientes(List *tickets) {
    int vacio = 1;
    for (void *it = list_first(tickets); it != NULL; it = list_next(tickets)) {
        Ticket *t = (Ticket*)it;
        if (t) {
            if (vacio) puts("-- PENDIENTES --");
            ticket_imprimir_linea(t);
            vacio = 0;
        }
    }
    if (vacio) puts("[INFO] No hay tickets pendientes.");
}

/* Busca por ID y muestra detalle */
static void buscar_por_id(List *tickets) {
    char linea[64];
    printf("ID a buscar: ");
    if (!leer_linea(linea, sizeof(linea))) { puts("[ERROR] Lectura"); return; }
    char *end=NULL;
    long v = strtol(linea, &end, 10);
    if (end == linea || *end != '\0') { puts("[ERROR] ID invalido"); return; }
    int id = (int)v;

    for (void *it = list_first(tickets); it != NULL; it = list_next(tickets)) {
        Ticket *t = (Ticket*)it;
        if (t && t->id == id) {
            ticket_imprimir_detalle(t);
            return;
        }
    }
    puts("[ERROR] No existe un ticket con ese ID.");
}

/* Destructor que puedes usar al limpiar la lista si tu TDAS lo permite:
   si tu list_clean no admite destructor, haremos un recorrido manual antes. */
static void destruir_ticket_cb(void *ptr) {
    ticket_destruir((Ticket*)ptr);
}

int main(void) {
    /* Crea la lista de tickets (de tu TDAS) */
    List *tickets = list_create();
    if (!tickets) { puts("Error creando lista"); return 1; }

    char opcion[8];
    for (;;) {
        mostrarMenuPrincipal();
        if (!leer_linea(opcion, sizeof(opcion))) break;

        if      (opcion[0] == '1') { registrar_ticket(tickets); }
        else if (opcion[0] == '2') { mostrar_pendientes(tickets); }
        else if (opcion[0] == '3') { buscar_por_id(tickets); }
        else if (opcion[0] == '4') { puts("Saliendo..."); break; }
        else                        { puts("Opcion no valida."); }

        presioneTeclaParaContinuar();
    }

    /* Liberar recursos:
       - si tu TDAS tiene list_clean(list, destructor) úsalo.
       - si solo tiene list_clean(list) sin destructor, primero recorre y libera cada Ticket*. */
    #if 0
    list_clean(tickets, destruir_ticket_cb);    // <- si tu implementación lo permite
    #else
    for (void *it = list_first(tickets); it != NULL; it = list_next(tickets)) {
        Ticket *t = (Ticket*)it;
        if (t) ticket_destruir(t);
    }
    list_clean(tickets);                        // libera nodos internos de la List
    #endif

    return 0;
}

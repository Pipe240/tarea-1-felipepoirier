// ticket.c (sin my_strdup)
#include "list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


Ticket* ticket_crear(int id, const char* descripcion) {
    Ticket* t = (Ticket*)malloc(sizeof(Ticket));
    if (!t) return NULL;

    t->id = id;

    /* reservar y copiar la descripción en heap (ANSI C) */
    const char* src = descripcion ? descripcion : "";
    size_t n = strlen(src) + 1;
    t->descripcion = (char*)malloc(n);
    if (!t->descripcion) {
        free(t);
        return NULL;
    }
    /* copia exacta, segura porque reservamos strlen+1 */
    memcpy(t->descripcion, src, n);

    t->prioridad = PRIORIDAD_BAJA;   /* por defecto */
    t->creado_en = time(NULL);
    return t;
}

void ticket_destruir(Ticket* t) {
    if (!t) return;
    free(t->descripcion);
    free(t);
}


const char* prioridad_str(Prioridad p) {
    switch (p) {
        case PRIORIDAD_ALTA:  return "ALTO";
        case PRIORIDAD_MEDIA: return "MEDIO";
        default:              return "BAJO";
    }
}

void ticket_cambiar_prioridad(Ticket* t, Prioridad nueva) {
    if (!t) return;
    t->prioridad = nueva;
}

static void to_lower_ascii(char* s) {
    for (; *s; ++s) *s = (char)tolower((unsigned char)*s);
}

int prioridad_desde_texto(const char* s, Prioridad* out) {
    if (!s || !out) return 0;
    char buf[32];

    snprintf(buf, sizeof(buf), "%s", s);
    buf[sizeof(buf)-1] = '\0';
    to_lower_ascii(buf);

    if (strcmp(buf, "alto") == 0 || strcmp(buf, "alta") == 0 || strcmp(buf, "a") == 0) {
        *out = PRIORIDAD_ALTA;  return 1;
    }
    if (strcmp(buf, "medio") == 0 || strcmp(buf, "media") == 0 || strcmp(buf, "m") == 0) {
        *out = PRIORIDAD_MEDIA; return 1;
    }
    if (strcmp(buf, "bajo") == 0 || strcmp(buf, "baja") == 0 || strcmp(buf, "b") == 0) {
        *out = PRIORIDAD_BAJA;  return 1;
    }
    return 0;
}

static void formatear_hora_std(time_t t, char* out, size_t n) {
    struct tm* tmv = localtime(&t); /* ANSI C */
    if (!tmv) { snprintf(out, n, "(hora)"); return; }
    strftime(out, n, "%Y-%m-%d %H:%M:%S", tmv);
}

void ticket_imprimir_linea(const Ticket* t) {
    if (!t) return;
    char when[32];
    formatear_hora_std(t->creado_en, when, sizeof(when));
    printf("[%s] ID=%d | %s | \"%s\"\n",
           prioridad_str(t->prioridad), t->id, when, t->descripcion);
}

void ticket_imprimir_detalle(const Ticket* t) {
    if (!t) return;
    char when[32];
    formatear_hora_std(t->creado_en, when, sizeof(when));
    printf("ID: %d\n", t->id);
    printf("Prioridad: %s\n", prioridad_str(t->prioridad));
    printf("Registro: %s\n", when);
    printf("Descripción: %s\n", t->descripcion);
}

/*
 * gb_save.c — Graph serialisation / deserialisation
 *
 * Derived from Donald E. Knuth's gb_save.w (© Stanford University 1993).
 */

#include "gb_save.h"
#include "gb_io.h"
#include "gb_graph.h"
#include <stdio.h>
#include <string.h>

#define MAX_SV_STRING 4095
#define MAX_SV_ID     154

/* ══════════════════════════════════════════════════════════════════════
 *  restore_graph
 * ══════════════════════════════════════════════════════════════════════ */

static long   comma_expected;
static Vertex *verts, *last_vert;
static Arc    *arcs,  *last_arc;
static char   item_buf[MAX_SV_STRING + 3 + 81];
#define buffer (&item_buf[MAX_SV_STRING + 3])

static long fill_field(util *l, char t)
{
    register char c;
    if (t != 'Z' && comma_expected) {
        if (gb_char() != ',') return (panic_code = syntax_error - 1);
        if (gb_char() == '\n') gb_newline();
        else gb_backup();
    } else comma_expected = 1;
    c = gb_char();
    switch (t) {
    case 'I':
        if (c == '-') l->I = -(long)gb_number(10);
        else { gb_backup(); l->I = gb_number(10); }
        break;
    case 'V':
        if (c == 'V') {
            l->V = verts + gb_number(10);
            if (l->V >= last_vert || l->V < verts)
                panic_code = syntax_error - 2;
        } else if (c == '0' || c == '1') l->I = c - '0';
        else panic_code = syntax_error - 3;
        break;
    case 'S':
        if (c != '"') panic_code = syntax_error - 6;
        else { register char *p;
            p = gb_string(item_buf, '"');
            while (*(p-2)=='\n' && *(p-3)=='\\' && p>item_buf+2 && p<=buffer) {
                gb_newline(); p = gb_string(p-3, '"');
            }
            if (gb_char() != '"') panic_code = syntax_error - 7;
            else if (item_buf[0] == '\0') l->S = null_string;
            else l->S = gb_save_string(item_buf);
        }
        break;
    case 'A':
        if (c == 'A') {
            l->A = arcs + gb_number(10);
            if (l->A >= last_arc || l->A < arcs) panic_code = syntax_error - 4;
        } else if (c == '0') l->A = NULL;
        else panic_code = syntax_error - 5;
        break;
    default: gb_backup(); break;
    }
    return panic_code;
}

#define fillin(loc, t) if (fill_field((util *)&(loc), (t))) goto sorry

static long finish_record(void)
{
    if (gb_char() != '\n') return (panic_code = syntax_error - 8);
    gb_newline(); comma_expected = 0; return 0;
}

Graph *restore_graph(char *f)
{
    Graph *g = NULL;
    register char *p;
    long m, n;

    gb_raw_open(f);
    if (io_errors) { panic_code = early_data_fault; goto sorry; }
    while (1) {
        gb_string(str_buf, ')');
        if (sscanf(str_buf,
                   "* GraphBase graph (util_types %14[ZIVSA],%ldV,%ldA",
                   str_buf+80, &n, &m) == 3 && strlen(str_buf+80) == 14) break;
        if (str_buf[0] != '*') { panic_code = syntax_error; goto sorry; }
    }

    g = gb_new_graph(0L);
    if (g == NULL) { panic_code = no_room; goto sorry; }
    gb_free(g->data);
    g->vertices = verts = gb_typed_alloc(n==0?1:n, Vertex, g->data);
    last_vert = verts + n;
    arcs = gb_typed_alloc(m==0?1:m, Arc, g->data);
    last_arc = arcs + m;
    if (gb_trouble_code) { panic_code = no_room+1; goto sorry; }
    strcpy(g->util_types, str_buf+80);
    gb_newline();
    if (gb_char() != '"') { panic_code = syntax_error+1; goto sorry; }
    p = gb_string(g->id, '"');
    if (*(p-2)=='\n' && *(p-3)=='\\' && p > g->id+2) {
        gb_newline(); gb_string(p-3, '"');
    }
    if (gb_char() != '"') { panic_code = syntax_error+2; goto sorry; }

    panic_code = 0; comma_expected = 1;
    fillin(g->n, 'I'); fillin(g->m, 'I');
    fillin(g->uu, g->util_types[8]); fillin(g->vv, g->util_types[9]);
    fillin(g->ww, g->util_types[10]); fillin(g->xx, g->util_types[11]);
    fillin(g->yy, g->util_types[12]); fillin(g->zz, g->util_types[13]);
    if (finish_record()) goto sorry;

    { register Vertex *v;
      gb_string(str_buf, '\n');
      if (strcmp(str_buf, "* Vertices") != 0)
          { panic_code = syntax_error+3; goto sorry; }
      gb_newline();
      for (v = verts; v < last_vert; v++) {
          fillin(v->name,'S'); fillin(v->arcs,'A');
          fillin(v->u, g->util_types[0]); fillin(v->v, g->util_types[1]);
          fillin(v->w, g->util_types[2]); fillin(v->x, g->util_types[3]);
          fillin(v->y, g->util_types[4]); fillin(v->z, g->util_types[5]);
          if (finish_record()) goto sorry;
      }
    }

    { register Arc *a;
      gb_string(str_buf, '\n');
      if (strcmp(str_buf, "* Arcs") != 0)
          { panic_code = syntax_error+4; goto sorry; }
      gb_newline();
      for (a = arcs; a < last_arc; a++) {
          fillin(a->tip,'V'); fillin(a->next,'A'); fillin(a->len,'I');
          fillin(a->a, g->util_types[6]); fillin(a->b, g->util_types[7]);
          if (finish_record()) goto sorry;
      }
    }

    { long s;
      gb_string(str_buf, '\n');
      if (sscanf(str_buf, "* Checksum %ld", &s) != 1)
          { panic_code = syntax_error+5; goto sorry; }
      if (gb_raw_close() != s && s >= 0)
          { panic_code = late_data_fault; goto sorry; }
    }
    return g;
sorry: gb_raw_close(); gb_recycle(g); return NULL;
}

/* ══════════════════════════════════════════════════════════════════════
 *  save_graph
 * ══════════════════════════════════════════════════════════════════════ */

static long  anomalies;
static FILE *save_file;
static char *buf_ptr;
static long  sv_magic;

static void flushout(void)
{
    *buf_ptr++ = '\n'; *buf_ptr = '\0';
    sv_magic = new_checksum(buffer, sv_magic);
    fputs(buffer, save_file);
    buf_ptr = buffer;
}

static void prepare_string(char *s)
{
    register char *p, *q;
    item_buf[0] = '"'; p = &item_buf[1];
    if (s == 0) goto sready;
    for (q = s; *q && p <= &item_buf[MAX_SV_STRING]; q++, p++)
        if (*q=='"'||*q=='\n'||*q=='\\'||imap_ord(*q)==unexpected_char)
            { anomalies |= 0x10; *p = '?'; }
        else *p = *q;
    if (*q) anomalies |= 0x2;
sready: *p = '"'; *(p+1) = '\0';
}

static void move_item(void)
{
    register long l = strlen(item_buf);
    if (buf_ptr + l > &buffer[78]) {
        if (l <= 78) flushout();
        else { register char *p = item_buf;
            if (buf_ptr > &buffer[77]) flushout();
            do { for (; buf_ptr < &buffer[78]; buf_ptr++, p++, l--)
                     *buf_ptr = *p;
                 *buf_ptr++ = '\\'; flushout();
            } while (l > 78);
            strcpy(buffer, p); buf_ptr = &buffer[l]; return;
        }
    }
    strcpy(buf_ptr, item_buf); buf_ptr += l;
}

static void translate_field(util *l, char t)
{
    if (comma_expected) *buf_ptr++ = ',';
    else comma_expected = 1;
    switch (t) {
    default: anomalies |= 0x1; /* fall through */
    case 'Z': buf_ptr--; if (l->I) anomalies |= 0x20; return;
    case 'I': sprintf(item_buf, "%ld", l->I); goto ready;
    case 'S': prepare_string(l->S); goto ready;
    case 'V':
        if (l->I == 1) { sprintf(item_buf, "%ld", l->I); goto ready; }
        if (l->V == NULL) { item_buf[0]='0'; item_buf[1]='\0'; goto ready; }
        if (l->V >= verts && l->V < last_vert)
            sprintf(item_buf, "V%ld", (long)(l->V - verts));
        else { anomalies |= 0x4; item_buf[0]='0'; item_buf[1]='\0'; }
        goto ready;
    case 'A':
        if (l->A == NULL) { item_buf[0]='0'; item_buf[1]='\0'; goto ready; }
        if (l->A >= arcs && l->A < last_arc)
            sprintf(item_buf, "A%ld", (long)(l->A - arcs));
        else { anomalies |= 0x4; item_buf[0]='0'; item_buf[1]='\0'; }
        goto ready;
    }
ready: move_item();
}

#define trans(loc, t) translate_field((util *)&(loc), (t))

long save_graph(Graph *g, char *f)
{
    register Vertex *v;
    register Arc *a;
    long n;

    if (g == NULL || g->vertices == NULL) return -1;
    anomalies = 0; n = g->n;
    verts = g->vertices; last_vert = g->vertices + n;

    { Arc *lo = NULL, *hi = NULL;
      for (v = g->vertices; v < g->vertices + n; v++)
          for (a = v->arcs; a; a = a->next) {
              if (lo == NULL || a < lo) lo = a;
              if (hi == NULL || a > hi) hi = a;
          }
      if (lo) { arcs = lo; last_arc = hi + 1; }
      else { arcs = last_arc = NULL; }
    }

    save_file = fopen(f, "wb");
    if (!save_file) return -2;

    fprintf(save_file, "* GraphBase graph (util_types ");
    { char *p;
      for (p = g->util_types; p < g->util_types+14; p++)
          if (*p=='Z'||*p=='I'||*p=='V'||*p=='S'||*p=='A') fputc(*p, save_file);
          else fputc('Z', save_file);
    }
    fprintf(save_file, ",%ldV,%ldA)\n", n, g->m);
    buf_ptr = buffer; sv_magic = 0;

    prepare_string(g->id);
    if ((int)strlen(g->id) > MAX_SV_ID) {
        strcpy(item_buf + MAX_SV_ID + 1, "\""); anomalies |= 0x2;
    }
    move_item(); comma_expected = 1;
    trans(g->n,'I'); trans(g->m,'I');
    trans(g->uu, g->util_types[8]); trans(g->vv, g->util_types[9]);
    trans(g->ww, g->util_types[10]); trans(g->xx, g->util_types[11]);
    trans(g->yy, g->util_types[12]); trans(g->zz, g->util_types[13]);
    flushout();

    fputs("* Vertices\n", save_file);
    for (v = g->vertices; v < g->vertices + n; v++) {
        comma_expected = 0;
        trans(v->name,'S'); trans(v->arcs,'A');
        trans(v->u, g->util_types[0]); trans(v->v, g->util_types[1]);
        trans(v->w, g->util_types[2]); trans(v->x, g->util_types[3]);
        trans(v->y, g->util_types[4]); trans(v->z, g->util_types[5]);
        flushout();
    }

    fputs("* Arcs\n", save_file);
    if (arcs)
        for (a = arcs; a < last_arc; a++) {
            comma_expected = 0;
            trans(a->tip,'V'); trans(a->next,'A'); trans(a->len,'I');
            trans(a->a, g->util_types[6]); trans(a->b, g->util_types[7]);
            flushout();
        }

    fprintf(save_file, "* Checksum %ld\n", sv_magic);
    fclose(save_file);
    return anomalies;
}

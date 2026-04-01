/*
 * gb_io.c — Input module for the Stanford GraphBase
 *
 * Derived from Donald E. Knuth's gb_io.w (© Stanford University 1993).
 */

#include "gb_io.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ── Private state ─────────────────────────────────────────────────── */

static char buffer[81];
static char *cur_pos = buffer;
static FILE *cur_file;
static char icode[256];
static long checksum_prime = (1L << 30) - 83;
static long magic;
static long line_no;
static long final_magic;
static long tot_lines;
static char more_data;
static char file_name[20];

static char *imap =
    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz_^~&@,;.:?!%#$+-*/|\\<=>()[]{}`'\" \n";

/* ── External variables ────────────────────────────────────────────── */

long io_errors;
char str_buf[STR_BUF_LENGTH];

/* ── Internal functions ────────────────────────────────────────────── */

static void icode_setup(void)
{
    register long k;
    register char *p;
    for (k = 0; k < 256; k++) icode[k] = unexpected_char;
    for (p = imap, k = 0; *p; p++, k++) icode[(unsigned char)*p] = (char)k;
}

static void fill_buf(void)
{
    register char *p;
    if (!fgets(buffer, sizeof(buffer), cur_file)) {
        io_errors |= file_ended_prematurely;
        buffer[0] = 0;
        more_data = 0;
    }
    for (p = buffer; *p; p++) ;
    if (p-- == buffer || *p != '\n') {
        io_errors |= missing_newline;
        p++;
    }
    while (--p >= buffer && *p == ' ') ;
    *++p = '\n'; *++p = 0;
    cur_pos = buffer;
}

/* ── External functions ────────────────────────────────────────────── */

char imap_chr(long d)
{
    return (d < 0 || d > (long)strlen(imap)) ? '\0' : imap[d];
}

long imap_ord(char c)
{
    if (!icode['1']) icode_setup();
    return icode[(unsigned char)c];
}

long new_checksum(char *s, long old_checksum)
{
    register long a = old_checksum;
    register char *p;
    for (p = s; *p; p++)
        a = (a + a + imap_ord(*p)) % checksum_prime;
    return a;
}

void gb_newline(void)
{
    if (++line_no > tot_lines) more_data = 0;
    if (more_data) {
        fill_buf();
        if (buffer[0] != '*')
            magic = new_checksum(buffer, magic);
    }
}

long gb_eof(void) { return !more_data; }

char gb_char(void)
{
    if (*cur_pos) return (*cur_pos++);
    return '\n';
}

void gb_backup(void)
{
    if (cur_pos > buffer) cur_pos--;
}

long gb_digit(char d)
{
    icode[0] = d;
    if (imap_ord(*cur_pos) < d) return icode[(unsigned char)*cur_pos++];
    return -1;
}

unsigned long gb_number(char d)
{
    register unsigned long a = 0;
    icode[0] = d;
    while (imap_ord(*cur_pos) < d)
        a = a * d + icode[(unsigned char)*cur_pos++];
    return a;
}

char *gb_string(char *p, char c)
{
    while (*cur_pos && *cur_pos != c)
        *p++ = *cur_pos++;
    *p++ = 0;
    return p;
}

void gb_raw_open(char *f)
{
    if (!icode['1']) icode_setup();
    cur_file = fopen(f, "r");
#ifdef DATA_DIRECTORY
    if (!cur_file && (strlen(DATA_DIRECTORY) + strlen(f) < STR_BUF_LENGTH)) {
        sprintf(str_buf, "%s%s", DATA_DIRECTORY, f);
        cur_file = fopen(str_buf, "r");
    }
#endif
    if (cur_file) {
        io_errors = 0;
        more_data = 1;
        line_no = magic = 0;
        tot_lines = 0x7fffffff;
        fill_buf();
    } else {
        io_errors = cant_open_file;
    }
}

long gb_open(char *f)
{
    strncpy(file_name, f, sizeof(file_name) - 1);
    gb_raw_open(f);
    if (cur_file) {
        sprintf(str_buf, "* File \"%s\"", f);
        if (strncmp(buffer, str_buf, strlen(str_buf)))
            return (io_errors |= bad_first_line);
        fill_buf();
        if (*buffer != '*') return (io_errors |= bad_second_line);
        fill_buf();
        if (*buffer != '*') return (io_errors |= bad_third_line);
        fill_buf();
        if (strncmp(buffer, "* (Checksum parameters ", 23))
            return (io_errors |= bad_fourth_line);
        cur_pos += 23;
        tot_lines = gb_number(10);
        if (gb_char() != ',') return (io_errors |= bad_fourth_line);
        final_magic = gb_number(10);
        if (gb_char() != ')') return (io_errors |= bad_fourth_line);
        gb_newline();
    }
    return io_errors;
}

long gb_close(void)
{
    if (!cur_file) return (io_errors |= no_file_open);
    fill_buf();
    sprintf(str_buf, "* End of file \"%s\"", file_name);
    if (strncmp(buffer, str_buf, strlen(str_buf)))
        io_errors |= bad_last_line;
    more_data = buffer[0] = 0;
    if (fclose(cur_file) != 0)
        return (io_errors |= cant_close_file);
    cur_file = NULL;
    if (line_no != tot_lines + 1)
        return (io_errors |= wrong_number_of_lines);
    if (magic != final_magic)
        return (io_errors |= wrong_checksum);
    return io_errors;
}

long gb_raw_close(void)
{
    if (cur_file) {
        fclose(cur_file);
        more_data = buffer[0] = 0;
        cur_pos = buffer;
        cur_file = NULL;
    }
    return magic;
}

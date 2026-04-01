/*
 * gb_io.h — Input module for the Stanford GraphBase
 *
 * Derived from Donald E. Knuth's gb_io.w (© Stanford University 1993).
 */

#ifndef GB_IO_H
#define GB_IO_H

#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define cant_open_file          0x1
#define cant_close_file         0x2
#define bad_first_line          0x4
#define bad_second_line         0x8
#define bad_third_line          0x10
#define bad_fourth_line         0x20
#define file_ended_prematurely  0x40
#define missing_newline         0x80
#define wrong_number_of_lines   0x100
#define wrong_checksum          0x200
#define no_file_open            0x400
#define bad_last_line           0x800
#define unexpected_char         127

#define STR_BUF_LENGTH 160

#define gb_raw_open  gb_r_open
#define gb_raw_close gb_r_close

extern long io_errors;
extern char str_buf[];

extern char  imap_chr(long d);
extern long  imap_ord(char c);
extern void  gb_newline(void);
extern long  new_checksum(char *s, long old_checksum);
extern long  gb_eof(void);
extern char  gb_char(void);
extern void  gb_backup(void);
extern long  gb_digit(char d);
extern unsigned long gb_number(char d);
extern char *gb_string(char *p, char c);
extern void  gb_raw_open(char *f);
extern long  gb_open(char *f);
extern long  gb_close(void);
extern long  gb_raw_close(void);

#ifdef __cplusplus
}
#endif

#endif /* GB_IO_H */

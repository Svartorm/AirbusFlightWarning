/*
 * Lot "Lecture des trames" (Dolovan) - unit tests of receive_message.
 * They cover the branches the binary can never reach : main always gives a
 * valid destination, and a normal input never fails to be read.
 * Criterion runs each test in its own process, so redirecting stdin is safe.
 */
#include <criterion/criterion.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../src/decodage.h"

/* Replaces stdin with a file holding `text`. */
static void feed_stdin(const char *text)
{
    char path[] = "/tmp/fw-stdin.XXXXXX";
    int fd = mkstemp(path);
    cr_assert_geq(fd, 0);
    cr_assert_eq(write(fd, text, strlen(text)), (ssize_t)strlen(text));
    close(fd);
    cr_assert_not_null(freopen(path, "r", stdin));
    unlink(path);
}

Test(receive_message, rejects_a_null_destination)
{
    feed_stdin("10110001010010000110100100100001\n");

    cr_expect_eq(receive_message(NULL), 1);
    /* The frame is left in stdin, nothing was consumed. */
    uint32_t trame;
    cr_expect_eq(receive_message(&trame), 0);
    cr_expect_eq(trame, 0xB1486921u);
}

Test(receive_message, reports_a_read_error)
{
    /* Reading a directory fails (EISDIR) : getchar sets the error flag. */
    cr_assert_not_null(freopen("/", "r", stdin));

    uint32_t trame = 0x12345678u;
    cr_expect_eq(receive_message(&trame), -1);
    cr_expect(ferror(stdin));
    cr_expect_eq(trame, 0x12345678u, "destination must stay untouched");
}

Test(receive_message, decodes_the_bits_most_significant_first)
{
    feed_stdin("10000000000000000000000000000001\n");

    uint32_t trame;
    cr_expect_eq(receive_message(&trame), 0);
    cr_expect_eq(trame, 0x80000001u);
}

Test(receive_message, rejects_invalid_characters_without_newline_at_eof)
{
    /* Only invalid characters then EOF : an invalid frame, not the end. */
    feed_stdin("XYZ");

    uint32_t trame;
    cr_expect_eq(receive_message(&trame), 1);
    cr_expect_eq(receive_message(&trame), -1);
}

Test(receive_message, rejects_an_empty_line)
{
    feed_stdin("\n");

    uint32_t trame;
    cr_expect_eq(receive_message(&trame), 1);
}

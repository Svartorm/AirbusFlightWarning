#ifndef FW_RUNNER_H
#define FW_RUNNER_H

/*
 * Helpers for the integration tests : run the Flight Warning binary in its own
 * temporary directory, feed it frames on stdin, and collect its exit status,
 * its standard streams and both log files.
 *
 * Header-only on purpose : the Makefile builds every tests/test_*.c into the
 * test runner, so helpers have to live in a header.
 */

#include <criterion/criterion.h>
#include <dirent.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

/* The tests run from build/test-run (see `make test`). */
#define FW_BINARY "../coverage/flight-warning"

/*---- Building the input ---------------------------------------------------*/

struct fw_input
{
    char *data;
    size_t len;
};

static inline void input_append(struct fw_input *in, const char *text)
{
    size_t add = strlen(text);
    char *grown = realloc(in->data, in->len + add + 1);
    cr_assert_not_null(grown);
    memcpy(grown + in->len, text, add + 1);
    in->data = grown;
    in->len += add;
}

/* Appends `value` as 32 '0'/'1' characters followed by a newline. */
static inline void input_frame(struct fw_input *in, uint32_t value)
{
    char line[34];
    for (int bit = 0; bit < 32; bit++)
        line[bit] = (value >> (31 - bit)) & 1u ? '1' : '0';
    line[32] = '\n';
    line[33] = '\0';
    input_append(in, line);
}

/* Appends `count` bus errors (first byte at 0) with different payloads. */
static inline void input_bus_errors(struct fw_input *in, int count)
{
    static uint32_t payload = 0x000001u;
    for (int i = 0; i < count; i++)
    {
        input_frame(in, payload & 0x00FFFFFFu);
        payload = payload * 7u + 0x0B0B0Bu;
    }
}

/*---- Running the binary ---------------------------------------------------*/

struct fw_result
{
    int exit_code;      // -1 if the process did not exit normally
    char *out;          // stdout
    char *err;          // stderr
    char *log1;         // logs/LOG_FW1.txt, NULL if absent
    char *log2;         // logs/LOG_FW2.txt, NULL if absent
};

static inline char *read_stream(FILE *stream)
{
    cr_assert_eq(fseek(stream, 0, SEEK_END), 0);
    long size = ftell(stream);
    cr_assert_geq(size, 0);
    rewind(stream);

    char *buffer = malloc((size_t)size + 1);
    cr_assert_not_null(buffer);
    size_t got = fread(buffer, 1, (size_t)size, stream);
    buffer[got] = '\0';
    return buffer;
}

static inline char *read_file(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file == NULL)
        return NULL;
    char *content = read_stream(file);
    fclose(file);
    return content;
}

static inline void remove_tree(const char *dir)
{
    char path[PATH_MAX];
    const char *logs[] = { "logs/LOG_FW1.txt", "logs/LOG_FW2.txt" };
    for (size_t i = 0; i < sizeof logs / sizeof *logs; i++)
    {
        snprintf(path, sizeof path, "%s/%s", dir, logs[i]);
        unlink(path);
    }
    snprintf(path, sizeof path, "%s/logs", dir);
    rmdir(path);
    rmdir(dir);
}

static inline struct fw_result run_fw(const char *input)
{
    char binary[PATH_MAX];
    cr_assert_not_null(realpath(FW_BINARY, binary),
                       "binary %s not found", FW_BINARY);

    char dir[] = "/tmp/fw-test.XXXXXX";
    cr_assert_not_null(mkdtemp(dir));
    char logs[sizeof dir + 5];
    snprintf(logs, sizeof logs, "%s/logs", dir);
    cr_assert_eq(mkdir(logs, 0700), 0);

    FILE *in = tmpfile();
    FILE *out = tmpfile();
    FILE *err = tmpfile();
    cr_assert(in && out && err);
    cr_assert_eq(fwrite(input, 1, strlen(input), in), strlen(input));
    cr_assert_eq(fflush(in), 0);
    rewind(in);

    pid_t child = fork();
    cr_assert_geq(child, 0);
    if (child == 0)
    {
        if (chdir(dir) == -1 ||
            dup2(fileno(in), STDIN_FILENO) == -1 ||
            dup2(fileno(out), STDOUT_FILENO) == -1 ||
            dup2(fileno(err), STDERR_FILENO) == -1)
            _exit(126);
        execl(binary, "flight-warning", (char *)NULL);
        _exit(127);
    }

    int status;
    cr_assert_eq(waitpid(child, &status, 0), child);

    struct fw_result result;
    result.exit_code = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    result.out = read_stream(out);
    result.err = read_stream(err);

    char path[PATH_MAX];
    snprintf(path, sizeof path, "%s/logs/LOG_FW1.txt", dir);
    result.log1 = read_file(path);
    snprintf(path, sizeof path, "%s/logs/LOG_FW2.txt", dir);
    result.log2 = read_file(path);

    fclose(in);
    fclose(out);
    fclose(err);
    remove_tree(dir);
    return result;
}

static inline void fw_result_free(struct fw_result *result)
{
    free(result->out);
    free(result->err);
    free(result->log1);
    free(result->log2);
}

/*---- Expected log lines ---------------------------------------------------*/

/* Appends "ERR - NUM D'ERREUR = from" ... "= to" to `in`. */
static inline void expect_errors(struct fw_input *in, int from, int to)
{
    char line[64];
    for (int i = from; i <= to; i++)
    {
        snprintf(line, sizeof line, "ERR - NUM D'ERREUR = %d\n", i);
        input_append(in, line);
    }
}

#endif /* FW_RUNNER_H */

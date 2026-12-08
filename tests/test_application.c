#include <criterion/criterion.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static void expect_invalid_input(const char *frame)
{
    FILE *input = tmpfile();
    FILE *errors = tmpfile();
    cr_assert_not_null(input);
    cr_assert_not_null(errors);
    cr_assert_geq(fputs(frame, input), 0);
    cr_assert_eq(fseek(input, 0, SEEK_SET), 0);

    pid_t child = fork();
    cr_assert_geq(child, 0);
    if (child == 0)
    {
        if (dup2(fileno(input), STDIN_FILENO) == -1 ||
            dup2(fileno(errors), STDERR_FILENO) == -1)
            _exit(126);

        execl("../coverage/flight-warning", "flight-warning", (char *)NULL);
        _exit(127);
    }

    int status;
    cr_assert_eq(waitpid(child, &status, 0), child);
    cr_assert(WIFEXITED(status));
    cr_assert_eq(WEXITSTATUS(status), 1);

    char message[128];
    rewind(errors);
    cr_assert_not_null(fgets(message, sizeof message, errors));
    cr_expect_not_null(strstr(message, "Error: invalid input"));
    fclose(errors);
    fclose(input);
}

Test(application, rejects_a_short_frame)
{
    expect_invalid_input("10101010\n");
}

Test(application, rejects_a_nonbinary_character)
{
    expect_invalid_input("1011000101001000011010010010000X\n");
}

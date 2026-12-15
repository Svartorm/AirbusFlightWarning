/*******************************
 **** Flight Warning System ****
 *******************************/

#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "../src/fws.h"

/* Test check_active_fw in an isolated directory */
static void check_role(int file_exists, int expected_role)
{
    char directory[] = "/tmp/fw-init-XXXXXX";

    int cwd = open(".", O_RDONLY);
    cr_assert_geq(cwd, 0);

    // Create a temp directory
    cr_assert_not_null(mkdtemp(directory));
    cr_assert_eq(chdir(directory), 0);

    // Create logs directory
    cr_assert_eq(mkdir("logs", 0700), 0);

    if (file_exists)
    {
        FILE *file = fopen("logs/fws_active.log", "w");
        cr_assert_not_null(file);
        fclose(file);
    }


    int role = check_active_fw();

    cr_expect_eq(role, expected_role);

    if (file_exists)
        unlink("logs/fws_active.log");

    rmdir("logs");

    cr_assert_eq(fchdir(cwd), 0);
    close(cwd);

    rmdir(directory);
}

/* No active FW exists */
Test(init, becomes_active_without_indicator)
{
    check_role(0, FWS_ACTIVE);
}

/* An active FW already exists */
Test(init, becomes_passive_with_indicator)
{
    check_role(1, FWS_PASSIVE);
}
/*******************************
 **** Flight Warning System ****
 *******************************/

#include "fw_runner.h"
#include <string.h>

/* REQ 005-002 and REQ 005-006 */
Test(startup, initializes_fw_roles_and_logs)
{
    struct fw_result r = run_fw(
        "10110001010010000110100100100001\n"
    );

    cr_expect_eq(r.exit_code, 0);

    cr_assert_not_null(r.log1);
    cr_assert_not_null(r.log2);

    cr_expect_eq(strncmp(r.log1, "FW1 - ACTIVE\n", strlen("FW1 - ACTIVE\n")), 0);

    cr_expect_eq(strncmp(r.log2, "FW2 - PASSIVE\n", strlen("FW2 - PASSIVE\n")), 0);


    cr_expect_neq(strcmp(r.log1, r.log2), 0);

    fw_result_free(&r);
}
/* REQ 002-001, REQ 002-008 and REQ 005-001 */
Test(routing, both_fw_receive_messages_in_order)
{
    struct fw_result r = run_fw(
        "10110010010010000110100100100001\n"
        "00100111010010000100111101010100\n"
        "10110010010010000110100100100001\n"
        "01001010010011000100111101010111\n"
    );

    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.err);

    cr_expect_str_eq(r.log1,
        "FW1 - ACTIVE\n"
        "TRACE - CAB - TEXT - ALE - Hi!\n"
        "TRACE - ENG - SON - ALA - HOT\n"
        "TRACE - CAB - TEXT - ALE - Hi!\n"
        "TRACE - HYD - LUM - ALE - LOW\n"
    );

    cr_expect_str_eq(r.log2,
        "FW2 - PASSIVE\n"
        "TRACE - CAB - TEXT - ALE - Hi!\n"
        "TRACE - ENG - SON - ALA - HOT\n"
        "TRACE - CAB - TEXT - ALE - Hi!\n"
        "TRACE - HYD - LUM - ALE - LOW\n"
    );

    fw_result_free(&r);
}

/* REQ 004-001 and REQ 005-003 */
Test(routing, only_active_fw_executes_action)
{
    struct fw_result r = run_fw(
        "10011001010011110100101100100001\n"
    );

    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.err);

    cr_expect_str_eq(r.log1,
        "FW1 - ACTIVE\n"
        "TRACE - LOAD - LUM & TEXT - INF - OK!\n"
        "ACTION - LOAD - LUM & TEXT - INF - OK!\n"
    );

    cr_expect_str_eq(r.log2,
        "FW2 - PASSIVE\n"
        "TRACE - LOAD - LUM & TEXT - INF - OK!\n"
    );

    cr_expect_null(strstr(r.log2, "ACTION - "));

    fw_result_free(&r);
}
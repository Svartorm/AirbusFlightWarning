/*
 * Lots "Première panne et relais", "Arrêt après la seconde panne" and
 * "Réinitialisation en fonctionnement" (Dolovan).
 * REQ 004-002 to 004-005, 005-004, 005-005 and 005-007.
 */
#include "fw_runner.h"

#define RESET      0xFFFFFFFFu
/* CAB / TEXT / INF / "Hi!" : confirmed on first reception */
#define FRAME_HI   0xB1486921u
#define TRACE_HI   "TRACE - CAB - TEXT - INF - Hi!\n"
#define ACTION_HI  "ACTION - CAB - TEXT - INF - Hi!\n"
#define END        "END OF ACTIVTIES - BYE BYE\n"
#define REINIT     "REINIT DEMANDEE au FW ACTIF\n"

/*---- Première panne et relais ----------------------------------------------*/

Test(first_failure, nine_bus_errors_do_not_stop_fw1)
{
    struct fw_input in = { 0 };
    input_bus_errors(&in, 9);
    input_frame(&in, FRAME_HI);

    struct fw_input log1 = { 0 };
    input_append(&log1, "FW1 - ACTIVE\n");
    expect_errors(&log1, 1, 9);
    input_append(&log1, TRACE_HI ACTION_HI);

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_eq(r.log1, log1.data);
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" TRACE_HI);
    fw_result_free(&r);
    free(in.data);
    free(log1.data);
}

Test(first_failure, fw1_stops_at_tenth_bus_error_and_fw2_takes_over)
{
    struct fw_input in = { 0 };
    input_bus_errors(&in, 10);
    input_frame(&in, FRAME_HI);     // must be handled by FW2 only

    struct fw_input log1 = { 0 };
    input_append(&log1, "FW1 - ACTIVE\n");
    expect_errors(&log1, 1, 10);
    input_append(&log1, END);       // and nothing after

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_eq(r.log1, log1.data);
    cr_expect_str_eq(r.log2,
                     "FW2 - PASSIVE\n" "FW2 - ACTIVE\n" TRACE_HI ACTION_HI);
    /* The action still reaches the cockpit, through FW2. */
    cr_expect_str_eq(r.out, "ACTION-CAB-TEXT-INF-Hi!\n");
    fw_result_free(&r);
    free(in.data);
    free(log1.data);
}

Test(first_failure, bus_errors_count_even_with_valid_frames_between)
{
    struct fw_input in = { 0 };
    input_bus_errors(&in, 5);
    input_frame(&in, FRAME_HI);
    input_bus_errors(&in, 5);

    struct fw_input log1 = { 0 };
    input_append(&log1, "FW1 - ACTIVE\n");
    expect_errors(&log1, 1, 5);
    input_append(&log1, TRACE_HI ACTION_HI);
    expect_errors(&log1, 6, 10);
    input_append(&log1, END);

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_eq(r.log1, log1.data);
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" TRACE_HI "FW2 - ACTIVE\n");
    fw_result_free(&r);
    free(in.data);
    free(log1.data);
}

/*---- Arrêt après la seconde panne ------------------------------------------*/

Test(second_failure, fw2_stops_and_the_program_ends)
{
    struct fw_input in = { 0 };
    input_bus_errors(&in, 20);
    /* Never read : the program must already be finished. An invalid frame
     * would make it exit with 1 and write on stderr. */
    input_frame(&in, FRAME_HI);
    input_append(&in, "not a frame\n");

    struct fw_input log2 = { 0 };
    input_append(&log2, "FW2 - PASSIVE\n" "FW2 - ACTIVE\n");
    expect_errors(&log2, 1, 10);
    input_append(&log2, END);

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.err);
    cr_expect_str_empty(r.out);
    cr_expect_str_eq(r.log2, log2.data);
    /* FW1 did not write anything after its own end. */
    const char *end1 = strstr(r.log1, END);
    cr_assert_not_null(end1);
    cr_expect_str_eq(end1, END);
    fw_result_free(&r);
    free(in.data);
    free(log2.data);
}

Test(second_failure, nineteen_bus_errors_keep_fw2_alive)
{
    struct fw_input in = { 0 };
    input_bus_errors(&in, 19);
    input_frame(&in, FRAME_HI);

    struct fw_input log2 = { 0 };
    input_append(&log2, "FW2 - PASSIVE\n" "FW2 - ACTIVE\n");
    expect_errors(&log2, 1, 9);
    input_append(&log2, TRACE_HI ACTION_HI);

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_eq(r.log2, log2.data);
    fw_result_free(&r);
    free(in.data);
    free(log2.data);
}

/*---- Réinitialisation en fonctionnement ------------------------------------*/

Test(reset, restarts_the_error_count_of_the_active_fw)
{
    struct fw_input in = { 0 };
    input_bus_errors(&in, 9);
    input_frame(&in, RESET);
    input_bus_errors(&in, 9);

    struct fw_input log1 = { 0 };
    input_append(&log1, "FW1 - ACTIVE\n");
    expect_errors(&log1, 1, 9);
    expect_errors(&log1, 1, 9);     // count restarted, no END

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_eq(r.log1, log1.data);
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" REINIT);
    fw_result_free(&r);
    free(in.data);
    free(log1.data);
}

Test(reset, tenth_error_after_reset_still_triggers_the_takeover)
{
    struct fw_input in = { 0 };
    input_bus_errors(&in, 9);
    input_frame(&in, RESET);
    input_bus_errors(&in, 10);

    struct fw_input log1 = { 0 };
    input_append(&log1, "FW1 - ACTIVE\n");
    expect_errors(&log1, 1, 9);
    expect_errors(&log1, 1, 10);
    input_append(&log1, END);

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_eq(r.log1, log1.data);
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" REINIT "FW2 - ACTIVE\n");
    fw_result_free(&r);
    free(in.data);
    free(log1.data);
}

Test(reset, is_not_traced_nor_executed_as_a_message)
{
    /* 0xFFFFFFFF would decode as FINFO / SON & LUM & TEXT / ALA. */
    struct fw_input in = { 0 };
    for (int i = 0; i < 5; i++)
        input_frame(&in, RESET);

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.out);
    cr_expect_str_eq(r.log1, "FW1 - ACTIVE\n");
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" REINIT REINIT REINIT REINIT REINIT);
    fw_result_free(&r);
    free(in.data);
}

Test(reset, after_takeover_resets_fw2_with_no_passive_left)
{
    struct fw_input in = { 0 };
    input_bus_errors(&in, 10);      // FW1 down
    input_bus_errors(&in, 9);
    input_frame(&in, RESET);
    input_bus_errors(&in, 9);       // FW2 still alive

    struct fw_input log2 = { 0 };
    input_append(&log2, "FW2 - PASSIVE\n" "FW2 - ACTIVE\n");
    expect_errors(&log2, 1, 9);
    expect_errors(&log2, 1, 9);

    struct fw_result r = run_fw(in.data);
    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_eq(r.log2, log2.data);
    fw_result_free(&r);
    free(in.data);
    free(log2.data);
}

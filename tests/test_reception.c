/*
 * Lot "Lecture des trames" (Dolovan) - REQ 002-001 and 002-002.
 * Each test runs the binary in its own temporary directory.
 */
#include "fw_runner.h"

/* CAB / TEXT / INF / "Hi!" : example of REQ 002-008 */
#define FRAME_HI   "10110001010010000110100100100001"
#define TRACE_HI   "TRACE - CAB - TEXT - INF - Hi!\n"
#define ACTION_HI  "ACTION - CAB - TEXT - INF - Hi!\n"
/* ENG / SON / INF / "Yo!" */
#define FRAME_YO   "00100101010110010110111100100001"
#define TRACE_YO   "TRACE - ENG - SON - INF - Yo!\n"
#define ACTION_YO  "ACTION - ENG - SON - INF - Yo!\n"

Test(reception, reads_a_valid_frame)
{
    struct fw_result r = run_fw(FRAME_HI "\n");

    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.err);
    cr_expect_str_eq(r.log1, "FW1 - ACTIVE\n" TRACE_HI ACTION_HI);
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" TRACE_HI);
    fw_result_free(&r);
}

Test(reception, reads_two_successive_frames_in_order)
{
    struct fw_result r = run_fw(FRAME_HI "\n" FRAME_YO "\n");

    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.err);
    cr_expect_str_eq(r.log1,
                     "FW1 - ACTIVE\n" TRACE_HI ACTION_HI TRACE_YO ACTION_YO);
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" TRACE_HI TRACE_YO);
    fw_result_free(&r);
}

Test(reception, reads_a_last_line_without_newline)
{
    struct fw_result r = run_fw(FRAME_HI "\n" FRAME_YO);

    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.err);
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" TRACE_HI TRACE_YO);
    fw_result_free(&r);
}

Test(reception, rejects_a_frame_longer_than_32_bits)
{
    struct fw_result r = run_fw(FRAME_HI "0\n");

    cr_expect_eq(r.exit_code, 1);
    cr_expect_not_null(strstr(r.err, "Error: invalid input"));
    /* Nothing from the rejected frame reaches the logs. */
    cr_expect_str_eq(r.log1, "FW1 - ACTIVE\n");
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n");
    fw_result_free(&r);
}

Test(reception, stops_reading_after_an_invalid_frame)
{
    struct fw_result r = run_fw(FRAME_HI "\n" "101\n" FRAME_YO "\n");

    cr_expect_eq(r.exit_code, 1);
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" TRACE_HI);
    fw_result_free(&r);
}

Test(reception, ends_normally_on_empty_input)
{
    struct fw_result r = run_fw("");

    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.err);
    cr_expect_str_empty(r.out);
    cr_expect_str_eq(r.log1, "FW1 - ACTIVE\n");
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n");
    fw_result_free(&r);
}

Test(reception, ends_normally_after_the_last_frame)
{
    struct fw_result r = run_fw(FRAME_HI "\n");

    cr_expect_eq(r.exit_code, 0);
    cr_expect_str_empty(r.err);
    cr_expect_str_eq(r.out, "ACTION-CAB-TEXT-INF-Hi!\n");
    fw_result_free(&r);
}

Test(reception, ignores_a_frame_with_an_error_field_and_keeps_reading)
{
    /* CAB / action 000 / INF / "Hi!" : not a bus error (first byte != 0)
     * but its action field is the error code of REQ 002-005. */
    struct fw_result r = run_fw("10100001010010000110100100100001\n"
                                FRAME_YO "\n");

    cr_expect_eq(r.exit_code, 0);
    cr_expect_not_null(strstr(r.err, "Warning"));
    cr_expect_str_eq(r.log2, "FW2 - PASSIVE\n" TRACE_YO);
    fw_result_free(&r);
}

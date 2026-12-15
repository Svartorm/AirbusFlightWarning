#include <criterion/criterion.h>
#include <criterion/parameterized.h>
#include <criterion/redirect.h>

#include "decodage.h"

/* Vérifie que la trame Hi! se décode en CAB, TEXT, INF et « Hi! ». */
Test(decodage, decodes_the_specification_example)
{
    message_t message;
    const uint8_t expected[] = { 'H', 'i', '!', '\0' };

    cr_assert_eq(decode_mesage(0xB1486921u, &message), 0);
    cr_expect_eq(message.equimement, EQ_CAB);
    cr_expect_eq(message.action, AQ_TEXT);
    cr_expect_eq(message.type, MSG_INF);
    cr_expect_arr_eq(message.message, expected, sizeof expected);
}

/* Vérifie les 147 en-têtes valides et la conservation des trois octets. */
Test(decodage, decodes_all_valid_header_combinations)
{
    const uint8_t expected[] = { 'A', '\0', 'B', '\0' };
    for (uint32_t equipment = 1; equipment <= 7; equipment++)
        for (uint32_t action = 1; action <= 7; action++)
            for (uint32_t type = 1; type <= 3; type++)
            {
                uint32_t frame = (equipment << 29) | (action << 26) |
                                 (type << 24) | 0x410042u;
                message_t message;
                cr_assert_eq(decode_mesage(frame, &message), 0,
                             "Valid frame 0x%08x was rejected", (unsigned)frame);
                cr_expect_eq(message.equimement, equipment);
                cr_expect_eq(message.action, action);
                cr_expect_eq(message.type, type);
                cr_expect_arr_eq(message.message, expected, sizeof expected);
            }
}

/* Vérifie qu'un champ à zéro ou une erreur bus est signalé. */
Test(decodage, reports_each_error_field)
{
    message_t message;

    cr_expect_eq(decode_mesage(0x11486921u, &message), 1); /* Equipment 000 */
    cr_expect_eq(decode_mesage(0xA1486921u, &message), 1); /* Action 000 */
    cr_expect_eq(decode_mesage(0xB0486921u, &message), 1); /* Category 00 */
    cr_expect_eq(decode_mesage(0x00486921u, &message), 1); /* Bus error */
}

/* Vérifie que le décodeur refuse une destination NULL. */
Test(decodage, rejects_a_null_destination)
{
    cr_expect_eq(decode_mesage(0xB1486921u, NULL), 1);
}

struct action_case
{
    message_t message;
    int status;
    char expected[64];
};

ParameterizedTestParameters(action_output, prints_the_expected_line)
{
    static struct action_case cases[] = {
        { { EQ_ENG, AQ_SON, MSG_INF, "Hi!" }, 0, "ACTION-ENG-SON-INF-Hi!\n" },
        { { EQ_HYD, AQ_LUM, MSG_ALE, "Hi!" }, 0, "ACTION-HYD-LUM-ALE-Hi!\n" },
        { { EQ_PRES, AQ_SON | AQ_LUM, MSG_ALA, "Hi!" }, 0,
          "ACTION-PRES-SON & LUM-ALA-Hi!\n" },
        { { EQ_LOAD, AQ_TEXT, MSG_INF, "Hi!" }, 0, "ACTION-LOAD-TEXT-INF-Hi!\n" },
        { { EQ_CAB, AQ_SON | AQ_TEXT, MSG_ALE, "Hi!" }, 0,
          "ACTION-CAB-SON & TEXT-ALE-Hi!\n" },
        { { EQ_LG, AQ_LUM | AQ_TEXT, MSG_ALA, "Hi!" }, 0,
          "ACTION-LG-LUM & TEXT-ALA-Hi!\n" },
        { { EQ_FINFO, AQ_SON | AQ_LUM | AQ_TEXT, MSG_INF, "Hi!" }, 0,
          "ACTION-FINFO-SON & LUM & TEXT-INF-Hi!\n" },
        { { EQ_BUS_ERR, AQ_ERR, MSG_ERR, "Hi!" }, 1, "ACTION-BUS_ERR-ERR-ERR- Hi! \n" },
        { { UINT8_MAX, UINT8_MAX, UINT8_MAX, "Hi!" }, 0,
          "ACTION-UNKNOWN-UNKNOWN-UNKNOWN-Hi!\n" },
    };

    return cr_make_param_array(struct action_case, cases, sizeof cases / sizeof cases[0]);
}

/* Vérifie la ligne affichée et le code de retour pour chaque cas du tableau. */
ParameterizedTest(struct action_case *test_case, action_output, prints_the_expected_line,
                  .init = cr_redirect_stdout)
{
    const message_t *message = &test_case->message;
    cr_expect_eq(output_action(&test_case->message), test_case->status,
                 "Unexpected status for equipment=%u, action=%u, type=%u",
                 (unsigned)message->equimement, (unsigned)message->action,
                 (unsigned)message->type);
    cr_assert_eq(fflush(stdout), 0);
    cr_expect_stdout_eq_str(test_case->expected);
}

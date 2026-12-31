#include <stdio.h>
#include <string.h>

#include "airbee_rejoin.h"

static int failures;

static void expect_true(int condition, const char *name)
{
  if (!condition) {
    fprintf(stderr, "FAIL %s\n", name);
    ++failures;
  } else {
    printf("PASS %s\n", name);
  }
}

int main(void)
{
  airbee_rejoin_reset();

  expect_true(airbee_rejoin_decide(SL_ZIGBEE_NO_NETWORK, true, false, false, false)
                == AIRBEE_REJOIN_TRY_SECURE,
              "1 factory-new tries stored-context rejoin before steering");

  airbee_rejoin_mark_joined();
  expect_true(airbee_rejoin_decide(SL_ZIGBEE_NO_NETWORK, true, false, false, false)
                == AIRBEE_REJOIN_TRY_SECURE,
              "2 previously paired NO_NETWORK uses secure rejoin");
  expect_true(airbee_rejoin_decide(SL_ZIGBEE_NO_NETWORK, true, false, false, false)
                != AIRBEE_REJOIN_STEER,
              "2b previously paired does not fall back to steering");

  expect_true(airbee_rejoin_decide(SL_ZIGBEE_JOINED_NETWORK_NO_PARENT,
                                  true, false, false, false)
                == AIRBEE_REJOIN_TRY_SECURE,
              "3 temporary parent loss requests secure move");

  expect_true(airbee_rejoin_decide(SL_ZIGBEE_JOINED_NETWORK_NO_PARENT,
                                  true, false, false, false)
                == AIRBEE_REJOIN_TRY_SECURE,
              "4 permanent parent loss still prefers secure rejoin");

  expect_true(airbee_rejoin_decide(SL_ZIGBEE_JOINING_NETWORK,
                                  true, false, false, false)
                == AIRBEE_REJOIN_WAIT_SDK,
              "5 coordinator restart wait while joining");

  airbee_rejoin_reset_backoff();
  expect_true(airbee_rejoin_backoff_ms() == 60000UL, "6 first backoff 1 min");
  airbee_rejoin_advance_backoff();
  expect_true(airbee_rejoin_backoff_ms() == 300000UL, "6b second backoff 5 min");
  airbee_rejoin_advance_backoff();
  airbee_rejoin_advance_backoff();
  airbee_rejoin_advance_backoff();
  expect_true(airbee_rejoin_backoff_ms() == 1800000UL, "6c cap 30 min");
  airbee_rejoin_advance_backoff();
  expect_true(airbee_rejoin_backoff_ms() == 1800000UL, "6d stays capped");

  airbee_rejoin_mark_joined();
  expect_true(airbee_rejoin_decide(SL_ZIGBEE_JOINED_NETWORK,
                                  true, false, false, false)
                == AIRBEE_REJOIN_IDLE,
              "7 network restored idle");

  airbee_rejoin_note_cycle_result(false);
  airbee_rejoin_note_cycle_result(false);
  expect_true(!airbee_rejoin_should_request_move(),
              "8 two failed cycles do not rejoin yet");
  airbee_rejoin_note_cycle_result(false);
  expect_true(airbee_rejoin_should_request_move(),
              "8b three failed cycles request rejoin");
  expect_true(airbee_rejoin_failed_cycles() == 3U,
              "8c three cycles not twelve cluster failures");

  airbee_rejoin_note_cycle_result(true);
  expect_true(airbee_rejoin_failed_cycles() == 0U
                && !airbee_rejoin_should_request_move(),
              "9 successful delivery resets counters");

  expect_true(airbee_rejoin_decide(SL_ZIGBEE_JOINED_NETWORK,
                                  true, false, true, false)
                == AIRBEE_REJOIN_WAIT_SDK,
              "13 rejoin already in progress");
  expect_true(airbee_rejoin_decide(SL_ZIGBEE_NO_NETWORK,
                                  true, true, false, false)
                == AIRBEE_REJOIN_WAIT_SDK,
              "14 steering already in progress");

  expect_true(airbee_rejoin_decide(SL_ZIGBEE_JOINED_NETWORK,
                                  false, false, false, false)
                == AIRBEE_REJOIN_WAIT_SDK,
              "16 bluetooth mode with Zigbee disabled");

  airbee_rejoin_reset();
  expect_true(!airbee_rejoin_credentials_known()
                && airbee_rejoin_decide(SL_ZIGBEE_NO_NETWORK,
                                        true, false, false, false)
                     == AIRBEE_REJOIN_TRY_SECURE,
              "17 factory reset tries rejoin, steering only if that cannot start");
  airbee_rejoin_mark_joined();
  airbee_rejoin_reset();
  expect_true(!airbee_rejoin_credentials_known(),
              "17b reboot clears RAM joined flag");
  airbee_rejoin_mark_joined();
  expect_true(airbee_rejoin_credentials_known()
                && airbee_rejoin_decide(SL_ZIGBEE_NO_NETWORK,
                                        true, false, false, false)
                     == AIRBEE_REJOIN_TRY_SECURE,
              "17c restored credentials still prefer secure rejoin");

  airbee_rejoin_mark_joined();
  for (int i = 0; i < 18; ++i) {
    airbee_rejoin_note_cycle_result(i % 4 != 0);
  }
  expect_true(airbee_rejoin_backoff_ms() <= 1800000UL,
              "18 repeated disconnect/reconnect stays bounded");

  expect_true(airbee_rejoin_backoff_ms() >= 60000UL,
              "19 no high-frequency retry");

  airbee_rejoin_mark_joined();
  expect_true(airbee_rejoin_credentials_known(),
              "20 credentials stay marked after recovery path");

  if (failures != 0) {
    fprintf(stderr, "%d tests failed\n", failures);
    return 1;
  }
  printf("all host tests passed\n");
  return 0;
}

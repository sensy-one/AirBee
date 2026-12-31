#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef AIRBEE_HOST_TEST
#include "sl_zigbee_types_stub.h"
#else
#include "stack/include/sl_zigbee_types.h"
#endif

typedef enum {
  AIRBEE_REJOIN_IDLE = 0,
  AIRBEE_REJOIN_WAIT_SDK,
  AIRBEE_REJOIN_TRY_SECURE,
  AIRBEE_REJOIN_STEER,
  AIRBEE_REJOIN_BACKOFF,
} airbee_rejoin_action_t;

void airbee_rejoin_reset(void);
void airbee_rejoin_mark_joined(void);
bool airbee_rejoin_credentials_known(void);
void airbee_rejoin_note_cycle_result(bool success);
uint8_t airbee_rejoin_failed_cycles(void);
bool airbee_rejoin_should_request_move(void);
void airbee_rejoin_clear_move_request(void);

airbee_rejoin_action_t airbee_rejoin_decide(sl_zigbee_network_status_t state,
                                            bool zigbee_enabled,
                                            bool commissioning_active,
                                            bool rejoin_in_progress,
                                            bool move_or_steering_busy);

uint32_t airbee_rejoin_backoff_ms(void);
void airbee_rejoin_advance_backoff(void);
void airbee_rejoin_reset_backoff(void);

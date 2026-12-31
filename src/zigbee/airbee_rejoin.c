#include "airbee_rejoin.h"

#define AIRBEE_REJOIN_FAIL_THRESHOLD 3U
#define AIRBEE_REJOIN_BACKOFF_COUNT  5U

static const uint32_t backoff_ms[AIRBEE_REJOIN_BACKOFF_COUNT] = {
  60000UL, 300000UL, 600000UL, 1200000UL, 1800000UL,
};

static bool credentials_known;
static uint8_t failed_cycles;
static uint8_t backoff_index;
static bool move_requested;

void airbee_rejoin_reset(void)
{
  credentials_known = false;
  failed_cycles = 0U;
  backoff_index = 0U;
  move_requested = false;
}

void airbee_rejoin_mark_joined(void)
{
  credentials_known = true;
  failed_cycles = 0U;
  backoff_index = 0U;
  move_requested = false;
}

bool airbee_rejoin_credentials_known(void)
{
  return credentials_known;
}

void airbee_rejoin_note_cycle_result(bool success)
{
  if (success) {
    failed_cycles = 0U;
    move_requested = false;
    return;
  }

  if (failed_cycles < 255U) {
    ++failed_cycles;
  }
  if (failed_cycles >= AIRBEE_REJOIN_FAIL_THRESHOLD) {
    move_requested = true;
  }
}

uint8_t airbee_rejoin_failed_cycles(void)
{
  return failed_cycles;
}

bool airbee_rejoin_should_request_move(void)
{
  return move_requested;
}

void airbee_rejoin_clear_move_request(void)
{
  move_requested = false;
}

airbee_rejoin_action_t airbee_rejoin_decide(sl_zigbee_network_status_t state,
                                            bool zigbee_enabled,
                                            bool commissioning_active,
                                            bool rejoin_in_progress,
                                            bool move_or_steering_busy)
{
  if (!zigbee_enabled || commissioning_active || rejoin_in_progress
      || move_or_steering_busy) {
    return AIRBEE_REJOIN_WAIT_SDK;
  }

  if (state == SL_ZIGBEE_JOINING_NETWORK || state == SL_ZIGBEE_LEAVING_NETWORK) {
    return AIRBEE_REJOIN_WAIT_SDK;
  }

  if (state == SL_ZIGBEE_JOINED_NETWORK) {
    if (move_requested) {
      return AIRBEE_REJOIN_TRY_SECURE;
    }
    return AIRBEE_REJOIN_IDLE;
  }

  if (state == SL_ZIGBEE_JOINED_NETWORK_NO_PARENT) {
    return AIRBEE_REJOIN_TRY_SECURE;
  }

  if (state == SL_ZIGBEE_NO_NETWORK) {
    return AIRBEE_REJOIN_TRY_SECURE;
  }

  return AIRBEE_REJOIN_WAIT_SDK;
}

uint32_t airbee_rejoin_backoff_ms(void)
{
  return backoff_ms[backoff_index];
}

void airbee_rejoin_advance_backoff(void)
{
  if ((backoff_index + 1U) < AIRBEE_REJOIN_BACKOFF_COUNT) {
    ++backoff_index;
  }
}

void airbee_rejoin_reset_backoff(void)
{
  backoff_index = 0U;
}

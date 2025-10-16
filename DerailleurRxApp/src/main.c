/*
 * WirelessShifter — Derailleur receiver application
 * Minimal header: company/license references removed per project policy.
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "ant_error.h"
#include "ant_interface.h"
#include "ant_parameters.h"
#include "ant_host_init.h"
#include "ant_multi_channels_encrypted_rx.h"

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

/**@brief Helper function for converting ANT message buffer to string.
 */
void convert_buf_to_hex_str(uint8_t* buf, uint8_t buf_size, char* hex_str) {
  // note: hex_str size is buf_size*3 + 1 to accommodate hex bytes string
  //       representation w/ spacing + null
  char* p_str = hex_str;
  for (uint8_t i = 0; i < buf_size; i++) {
    uint8_t upper = ((buf[i] >> 4) & 0x0F);
    uint8_t lower = ((buf[i] >> 0) & 0x0F);
    if (upper < 0x0A) {
      *p_str++ = upper + 0x30;
    } else {
      *p_str++ = upper - 0x0A + 0x41;
    }
    if (lower < 0x0A) {
      *p_str++ = lower + 0x30;
    } else {
      *p_str++ = lower - 0x0A + 0x41;
    }
    // space
    *p_str++ = 0x20;
  }
  // null terminate
  *p_str = '\0';
}

/**@brief Function for handling a ANT stack event.
 *
 * @param[in] p_ant_evt  ANT stack event.
 */
static void ant_evt_handler(ant_evt_t* p_ant_evt) {
  // hex_str size: 2 digit hex representations + spaces + null termination
  char hex_str[MESG_BUFFER_SIZE * 3 + 1];

  if (p_ant_evt->event) {
    convert_buf_to_hex_str(p_ant_evt->message.ANT_MESSAGE_aucMessage,
                           p_ant_evt->message.ANT_MESSAGE_ucSize + MESG_SIZE_SIZE + MESG_ID_SIZE,
                           hex_str);
  }

  // print out applicable decoded events
  switch (p_ant_evt->event) {
    case EVENT_TX:
      LOG_INF("CH %d - EVENT_TX - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_RX_SEARCH_TIMEOUT:
      LOG_INF("CH %d - EVENT_RX_SEARCH_TIMEOUT - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_RX_FAIL:
      LOG_INF("CH %d - EVENT_RX_FAIL - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_TRANSFER_RX_FAILED:
      LOG_INF("CH %d - EVENT_TRANSFER_RX_FAILED - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_TRANSFER_TX_COMPLETED:
      LOG_INF("CH %d - EVENT_TRANSFER_TX_COMPLETED - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_TRANSFER_TX_FAILED:
      LOG_INF("CH %d - EVENT_TRANSFER_TX_FAILED - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_CHANNEL_CLOSED:
      LOG_INF("CH %d - EVENT_CHANNEL_CLOSED - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_RX_FAIL_GO_TO_SEARCH:
      LOG_INF("CH %d - EVENT_RX_FAIL_GO_TO_SEARCH - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_CHANNEL_COLLISION:
      LOG_INF("CH %d - EVENT_CHANNEL_COLLISION - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_TRANSFER_TX_START:
      LOG_INF("CH %d - EVENT_TRANSFER_TX_START - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_TRANSFER_NEXT_DATA_BLOCK:
      LOG_INF("CH %d - EVENT_TRANSFER_NEXT_DATA_BLOCK - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_RX:
      LOG_INF("CH %d - EVENT_RX - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_ENCRYPT_NEGOTIATION_SUCCESS:
      LOG_INF("CH %d - EVENT_ENCRYPT_NEGOTIATION_SUCCESS - %s", p_ant_evt->channel, hex_str);
      break;
    case EVENT_ENCRYPT_NEGOTIATION_FAIL:
      LOG_INF("CH %d - EVENT_ENCRYPT_NEGOTIATION_FAIL - %s", p_ant_evt->channel, hex_str);
      break;

    default:
      LOG_INF("CH %d - %s", p_ant_evt->channel, hex_str);
      break;
  }
}

/**@brief Function for dispatching an ANT stack event to handlers
 *
 * @param[in] p_ant_evt  ANT stack event.
 */
void ant_evt_dispatch(ant_evt_t * p_ant_evt) {
   ant_se_event_handler(p_ant_evt);
   ant_evt_handler(p_ant_evt);
}

/**@brief Function for ANT stack initialization.
 */
ant_err_t ant_stack_setup(void) {
  ant_err_t err_code;

  err_code = ant_init();
  if (err_code == 0) {
    LOG_INF("ANT Version %s", ANT_VERSION_STRING);
  } else {
    LOG_ERR("ant_init failed: 0x%X", err_code);
  }

  err_code = ant_cb_register(&ant_evt_dispatch);
  if (err_code) {
    LOG_ERR("ant_cb_register() failed: 0x%X", err_code);
  }

  return err_code;
}

int main(void) {
  ant_err_t err_code;

  err_code = ant_stack_setup();
  if (err_code) {
    LOG_ERR("ant_stack_setup() failed: 0x%X", err_code);
    goto ERROR_EXIT;
  }

  ant_se_num_of_decrypted_channels_display();

  // Setup as an RX Slave.
  err_code = ant_se_channel_rx_broadcast_setup();
  if (err_code) {
    goto ERROR_EXIT;
  }

  LOG_INF("ANT Encrypted Broadcast RX example started");

  return 0;

ERROR_EXIT:
  k_oops();

  return 0;
}



#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "ant_error.h"
#include "ant_interface.h"
#include "ant_parameters.h"
#include "ant_multi_channels_encrypted_tx.h"
#include "ant_host_init.h"
#include "ant_channel_config.h"
#include "ant_encrypt_config.h"

LOG_MODULE_REGISTER(ant_multi_channels_encrypted_tx, LOG_LEVEL_INF);

#define ANT_EXT_ASSIGN     0x00                    /**< ANT Ext Assign. */

/** ANT channel network. */
#define ANT_CHANNEL_DEFAULT_NETWORK 0x00

/** Size of the broadcast data buffer. */
#define BROADCAST_DATA_BUFFER_SIZE  ANT_STANDARD_DATA_PAYLOAD_SIZE

/** Encryption key. */
#define CRYPTO_KEY                 {0x03, 0x01, 0x04, 0x01, 0x05, 0x09, 0x02, 0x06, 0x05, 0x03, \
                                    0x05, 0x08, 0x09, 0x07, 0x09, 0x03}

#define UNIQUE_DEVICE_ID           {0x01, 0x23, 0x45, 0x67};

/** Number of channels to open <1,CONFIG_ANT_ENCRYPTION_NUM_CHANNELS>. */
#define NUMBER_OF_CHANNELS_TO_OPEN CONFIG_ANT_ENCRYPTION_NUM_CHANNELS

/** Counters to increment the ANT broadcast data payload. */
static uint8_t m_counter[NUMBER_OF_CHANNELS_TO_OPEN] = { 0u };

/** Primary data transmit buffers. */
static uint8_t m_broadcast_data[BROADCAST_DATA_BUFFER_SIZE] = { 0 };

// Private variables.
/** Gear shift command data. */
static uint8_t m_gear_shift_command = 0x00; // 0x00 = no command, 0x01 = shift up, 0x02 = shift down

/** Number of channels open. */
static uint8_t m_num_open_channels = 0;

ant_err_t ant_multi_channels_encrypted_channel_tx_broadcast_setup(void)
{
  uint32_t err_code;
  uint32_t i;

  uint8_t crypto_key[] = CRYPTO_KEY;
  uint8_t device_id[] = UNIQUE_DEVICE_ID;

  ANT_ENCRYPT_STACK_SETTINGS_BASE_DEF(se_conf, crypto_key, device_id);

  ant_encrypt_channel_settings_t channel_crypto_settings = {
    .mode            = ENCRYPTION_BASIC_REQUEST_MODE,
    .key_index       = 0,
    .decimation_rate = 1
  };

  ant_channel_config_t m_channel_config = {
      .channel_type      = CHANNEL_TYPE_MASTER,
      .ext_assign        = ANT_EXT_ASSIGN,
      .rf_freq           = CONFIG_RF_FREQ,
      .transmission_type = CONFIG_ID_TRANS_TYPE,
      .device_type       = CONFIG_ID_DEV_TYPE,
      .channel_period    = CONFIG_CHAN_PERIOD,
      .network_number    = ANT_CHANNEL_DEFAULT_NETWORK,
      .p_crypto_settings = &channel_crypto_settings
      // .device_number and .channel_number structure members are set below separately.
  };

  err_code = ant_stack_encryption_config(&ANT_ENCRYPT_STACK_SETTINGS_BASE(se_conf));
  if (err_code) {
      LOG_ERR("ant_stack_encryption_config() failed: 0x%X", err_code);
      return err_code;
  }

  for (i = 0; i < NUMBER_OF_CHANNELS_TO_OPEN; i++) {
    // Fill variable channel ID.
    m_channel_config.channel_number = i;
    m_channel_config.device_number  = i + 1;

    err_code = ant_channel_init(&m_channel_config);
    if (err_code) {
        LOG_ERR("ant_channel_init() failed: 0x%X", err_code);
        return err_code;
    }

    // Open channel.
    err_code = ant_channel_open(i);
    if (err_code) {
        LOG_ERR("ant_channel_open() failed: 0x%X", err_code);
        return err_code;
    }

    LOG_INF("Encrypted channel %d opened successfully", i);
    m_num_open_channels++;
  }

  return err_code;
}

void ant_multi_channels_encrypted_event_handler(ant_evt_t * p_ant_evt) {
  uint32_t err_code;

  switch (p_ant_evt->event) {
    // ANT broadcast success.
    // Increment the counter and send a new broadcast.
    case EVENT_TX:
      // Increment the counter.
      m_counter[p_ant_evt->channel]++;

      // Assign a new value to the broadcast data.
      m_broadcast_data[BROADCAST_DATA_BUFFER_SIZE - 1] = m_counter[p_ant_evt->channel];
      m_broadcast_data[BROADCAST_DATA_BUFFER_SIZE - 2] = m_gear_shift_command;
      if(m_gear_shift_command != 0x00) {
        LOG_INF("Sending gear shift command: 0x%02X", m_gear_shift_command);
        m_gear_shift_command = 0x00;
      }

      // Broadcast the data.
      err_code = ant_broadcast_message_tx(p_ant_evt->channel,
                                          BROADCAST_DATA_BUFFER_SIZE,
                                          m_broadcast_data);
      if (err_code) {
        LOG_ERR("ant_broadcast_message_tx() failed: 0x%X", err_code);
      }
      break;

    default:
      break;
  }
}

/**@brief Function to set gear shift command.
 *
 * @param[in] command  Gear shift command (0x00 = no command, 0x01 = shift up, 0x02 = shift down)
 */
void ant_set_gear_shift_command(uint8_t command) {
  m_gear_shift_command = command;
}

/**@brief Function to get current gear shift command.
 *
 * @return Current gear shift command
 */
uint8_t ant_get_gear_shift_command(void) {
  return m_gear_shift_command;
}

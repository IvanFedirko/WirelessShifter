
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/devicetree.h>

#include "ant_error.h"
#include "ant_interface.h"
#include "ant_parameters.h"
#include "ant_host_init.h"
#include "ant_multi_channels_encrypted_tx.h"

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

// button0 access
#define BUTTON_NODE_0 DT_ALIAS(sw0)
static const struct gpio_dt_spec button0 = GPIO_DT_SPEC_GET(BUTTON_NODE_0, gpios);

// button1 access
#define BUTTON_NODE_1 DT_ALIAS(sw1)
static const struct gpio_dt_spec button1 = GPIO_DT_SPEC_GET(BUTTON_NODE_1, gpios);

// led1 access
#define LED_NODE_1 DT_ALIAS(led1)
static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(LED_NODE_1, gpios);

// led0 access
#define LED_NODE_0 DT_ALIAS(led0)
static const struct gpio_dt_spec led0 = GPIO_DT_SPEC_GET(LED_NODE_0, gpios);

static void update_trigger_button0(struct k_work *work)
{
  gpio_pin_toggle_dt(&led0);
  
  /* Send gear shift up command via encrypted ANT message */
  ant_set_gear_shift_command(0x01); // 0x01 = shift up
  LOG_INF("Gear shift up command sent");
}

static void update_trigger_button1(struct k_work *work)
{
  gpio_pin_toggle_dt(&led1);
  
  /* Send gear shift down command via encrypted ANT message */
  ant_set_gear_shift_command(0x02); // 0x02 = shift down
  LOG_INF("Gear shift down command sent");
}

// Create struct for callback
static struct gpio_callback button_cb_data_0;
static struct gpio_callback button_cb_data_1;

struct button0_trigger
{
  struct k_work work;
  bool status;

} button0_trigger;

struct button1_trigger
{
  struct k_work work;
  bool status;

} button1_trigger;

void button_pressed0(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
  k_work_submit(&button0_trigger.work);
  LOG_WRN("Button0 pressed - Gear shift up");
}

void button_pressed1(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
  k_work_submit(&button1_trigger.work);
  LOG_WRN("Button1 pressed - Gear shift down");
}

/**@brief Helper function for converting ANT message buffer to string.
 */
void convert_buf_to_hex_str(uint8_t *buf, uint8_t buf_size, char *hex_str)
{
  // note: hex_str size is buf_size*3 + 1 to accommodate hex bytes string
  //       representation w/ spacing + null
  char *p_str = hex_str;
  for (uint8_t i = 0; i < buf_size; i++)
  {
    uint8_t upper = ((buf[i] >> 4) & 0x0F);
    uint8_t lower = ((buf[i] >> 0) & 0x0F);
    if (upper < 0x0A)
    {
      *p_str++ = upper + 0x30;
    }
    else
    {
      *p_str++ = upper - 0x0A + 0x41;
    }
    if (lower < 0x0A)
    {
      *p_str++ = lower + 0x30;
    }
    else
    {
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
static void ant_evt_handler(ant_evt_t *p_ant_evt)
{
  // hex_str size: 2 digit hex representations + spaces + null termination
  char hex_str[MESG_BUFFER_SIZE * 3 + 1];

  if (p_ant_evt->event)
  {
    // Show the encrypted message data
    convert_buf_to_hex_str(p_ant_evt->message.ANT_MESSAGE_aucMessage,
                           p_ant_evt->message.ANT_MESSAGE_ucSize + MESG_SIZE_SIZE + MESG_ID_SIZE,
                           hex_str);
  }

  // print out applicable decoded events
  switch (p_ant_evt->event)
  {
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
    LOG_INF("Encryption negotiation successful! Encrypted transmission now active.");
    break;
  case EVENT_ENCRYPT_NEGOTIATION_FAIL:
    LOG_INF("CH %d - EVENT_ENCRYPT_NEGOTIATION_FAIL - %s", p_ant_evt->channel, hex_str);
    LOG_INF("Encryption negotiation failed. Transmission may not be encrypted.");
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
void ant_evt_dispatch(ant_evt_t *p_ant_evt)
{
  ant_multi_channels_encrypted_event_handler(p_ant_evt);
  ant_evt_handler(p_ant_evt);
}

/**@brief Function for ANT stack initialization.
 */
ant_err_t ant_stack_setup(void)
{
  ant_err_t err_code;

  err_code = ant_init();
  if (err_code == 0)
  {
    LOG_INF("ANT Version %s", ANT_VERSION_STRING);
  }
  else
  {
    LOG_ERR("ant_init failed: 0x%X", err_code);
  }

  err_code = ant_cb_register(&ant_evt_dispatch);
  if (err_code)
  {
    LOG_ERR("ant_cb_register() failed: 0x%X", err_code);
  }

  return err_code;
}

int main(void)
{

  if (!device_is_ready(button0.port))
  {
    LOG_ERR("GPIO port button0 is not ready");
    return -1;
  }

  if (!device_is_ready(button1.port))
  {
    LOG_ERR("GPIO port button1 is not ready");
    return -1;
  }

  if (!device_is_ready(led0.port))
  {
    LOG_ERR("GPIO port led0 is not ready");
    return -1;
  }

  if (!device_is_ready(led1.port))
  {
    LOG_ERR("GPIO port led1 is not ready");
    return -1;
  }

  if (!device_is_ready(led0.port))
  {
    LOG_ERR("GPIO port led0 is not ready");
    return -1;
  }

  if (gpio_pin_configure_dt(&button0, GPIO_INPUT) < 0)
  {
    LOG_ERR("GPIO pin button0 is not configured");
    return -1;
  }
  if (gpio_pin_configure_dt(&button1, GPIO_INPUT) < 0)
  {
    LOG_ERR("GPIO pin button1 is not configured");
    return -1;
  }
  if (gpio_pin_configure_dt(&led0, GPIO_OUTPUT_ACTIVE) < 0)
  {
    LOG_ERR("GPIO pin led0 is not configured");
    return -1;
  }
  if (gpio_pin_configure_dt(&led1, GPIO_OUTPUT_ACTIVE) < 0)
  {
    LOG_ERR("GPIO pin led1 is not configured");
    return -1;
  }

  if (gpio_pin_interrupt_configure_dt(&button0, GPIO_INT_EDGE_TO_ACTIVE) < 0)
  {
    LOG_ERR("GPIO pin button0 is not configured");
    return -1;
  }
  if (gpio_pin_interrupt_configure_dt(&button1, GPIO_INT_EDGE_TO_ACTIVE) < 0)
  {
    LOG_ERR("GPIO pin button1 is not configured");
    return -1;
  }

  k_work_init(&button0_trigger.work, update_trigger_button0);
  k_work_init(&button1_trigger.work, update_trigger_button1);

  gpio_init_callback(&button_cb_data_0, button_pressed0, BIT(button0.pin));
  gpio_init_callback(&button_cb_data_1, button_pressed1, BIT(button1.pin));

  gpio_add_callback(button0.port, &button_cb_data_0);
  gpio_add_callback(button1.port, &button_cb_data_1);

  ant_err_t err_code;

  err_code = ant_stack_setup();
  if (err_code)
  {
    LOG_ERR("ant_stack_setup() failed: 0x%X", err_code);
    goto ERROR_EXIT;
  }

  // Setup Channel 0 as a TX Master Only.
  err_code = ant_multi_channels_encrypted_channel_tx_broadcast_setup();
  if (err_code)
  {
    goto ERROR_EXIT;
  }

  LOG_INF("Bike Shifter ANT Transmitter started");

  return 0;

ERROR_EXIT:
  k_oops();

  return 0;
}

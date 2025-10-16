
#ifndef ANT_MULTI_CHANNELS_ENCRYPTED_TX_H__
#define ANT_MULTI_CHANNELS_ENCRYPTED_TX_H__

#include "ant_error.h"
#include "ant_host_init.h"

#ifdef __cplusplus
extern "C" {
#endif

/**@brief Function for handling an ANT stack event.
 *
 * This function is called from the ANT stack event interrupt handler after an ANT stack
 * event has been received.
 *
 * @param[in] p_ant_evt  ANT stack event.
 */
void ant_multi_channels_encrypted_event_handler(ant_evt_t * p_ant_evt);

/**@brief Function for setting up the ANT module to be ready for TX broadcast.
 *
 * The following commands are issued in this order:
 * - Enable the number of channels specified in NUMBER_OF_CHANNELS_TO_OPEN
 * - Set up encryption
 * - Loop through the channels and perform the following commands on each channel:
 *      - Assign channel
 *      - Enable encryption on this channel
 *      - Set channel period
 *      - Set RF frequency
 *      - Set channel ID
 *      - Open channel
 */
ant_err_t ant_multi_channels_encrypted_channel_tx_broadcast_setup(void);

/**@brief Function to set gear shift command.
 *
 * @param[in] command  Gear shift command (0x00 = no command, 0x01 = shift up, 0x02 = shift down)
 */
void ant_set_gear_shift_command(uint8_t command);

/**@brief Function to get current gear shift command.
 *
 * @return Current gear shift command
 */
uint8_t ant_get_gear_shift_command(void);



#ifdef __cplusplus
}
#endif

#endif // ANT_MULTI_CHANNELS_ENCRYPTED_TX_H__

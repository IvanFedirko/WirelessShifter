/*
 * WirelessShifter — ANT encrypted RX interfaces
 * Minimal header: company/license references removed per project policy.
 */

#ifndef ANT_MULTI_CHANNELS_ENCRYPTED_RX_H__
#define ANT_MULTI_CHANNELS_ENCRYPTED_RX_H__

#include "ant_error.h"
#include "ant_host_init.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Function to print out the number of currently tracking channels
 */
void ant_se_num_of_decrypted_channels_display(void);

/**@brief Function for setting up the ANT module to be ready for RX broadcast.
 *
 * The following commands are issued in this order:
 * - Enable the number of channels specified in NUMBER_OF_CHANNELS_TO_OPEN
 * - Set up encryption
 * - Loop through the channels and perform the following commands on each channel:
 *      - Assign channel
 *      - Set channel period
 *      - Set RF frequency
 *      - Set channel ID
 *      - Open channel
 */
ant_err_t ant_se_channel_rx_broadcast_setup (void);

/**@brief Function for handling application specific events.
 *
 * @param[in] p_ant_evt  Pointer to ANT stack event message structure.
 */
void ant_se_event_handler(ant_evt_t * p_ant_event);

#ifdef __cplusplus
}
#endif

#endif // ANT_MULTI_CHANNELS_ENCRYPTED_RX_H__

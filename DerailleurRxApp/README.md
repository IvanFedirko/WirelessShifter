## DerailleurRxApp — ANT Multi-Channel Encrypted Receiver

This app is based on the nRF Connect SDK ANT Encrypted Multi-Channel RX sample. It configures one or more encrypted ANT slave channels to receive messages from a paired transmitter (the shifter). It demonstrates encryption negotiation and logs RX events over RTT.

### Overview

- Encrypted channels are allocated in the ANT stack; negotiation is handled by the ANT Encrypt Config library.
- Default settings open one channel and print decrypted-channel counts and ANT events.

### Channel configuration

| Parameter           | Transmitter   | Receiver        |
|---------------------|---------------|-----------------|
| Channel type        | Master (0x10) | Slave (0x00)    |
| Network key         | Public        | Public          |
| RF channel          | 66 (2466 MHz) | 66 (2466 MHz)   |
| Device number       | ANT Ch # + 1  | ANT Ch # + 1    |
| Device type         | 0x02          | 0x02            |
| Transmission type   | 0x01          | 0x01            |
| Channel period      | 8192 (4 Hz)   | 8192 (4 Hz)     |

### Requirements

- nRF Connect SDK set up (`ZEPHYR_BASE` configured)
- Development kit:
  - `nrf52840dk/nrf52840` 

### Configuration

- Generic app configuration: `prj.conf` (single-core or dual-core cpuapp)
- Network core config for dual-core: `sysbuild/ant_rpc` subdirectory

Key options in `prj.conf`:

- `CONFIG_ANT=y` enables ANT stack
- `CONFIG_ANT_ENCRYPTED_CHANNELS=15` and `CONFIG_ANT_ENCRYPTION_NUM_CHANNELS=1` control encrypted channels
- `CONFIG_ANT_ENCRYPTION_NEGOTIATION_SLAVE=y` enables negotiation on receiver
- Logging over RTT: `CONFIG_LOG=y`, `CONFIG_LOG_BACKEND_RTT=y`, `CONFIG_USE_SEGGER_RTT=y`

### Run

Open RTT viewer to see logs. Example output after pairing with a compatible encrypted transmitter:

```text
[00:00:00.436,218] <inf> ant_multi_channels_encrypted_rx: num_decrypted_channels: 0
[00:00:00.440,582] <inf> main: ANT Encrypted Broadcast RX example started
[00:00:02.112,670] <inf> main: CH 0 - EVENT_RX - 09 4E 00 0C B3 53 0F 01 E3 19 41
[00:00:02.381,561] <inf> ant_multi_channels_encrypted_rx: num_decrypted_channels: 1
[00:00:02.381,591] <inf> main: CH 0 - EVENT_ENCRYPT_NEGOTIATION_SUCCESS - 07 40 00 01 38 01 23 45 67
```

### Notes

- Encryption key and unique device ID are defined in code for demonstration. Replace with your project’s proper keys and IDs.
- Comply with ANT licensing. Do not redistribute source containing the ANT+ Network Key.



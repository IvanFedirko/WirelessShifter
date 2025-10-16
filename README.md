## WirelessShifter

WirelessShifter is a dual-project workspace for an ANT-based bicycle shifting system prototype:

- `DerailleurRxApp`: Receiver/derailleur-side firmware using the ANT Encrypted Multi-Channel RX sample as a base. Targets Nordic nRF SoCs (nRF5340 DK or nRF52840 DK) and listens for encrypted shifter transmissions.
- `ShifterApp` : Transmitter/shifter-side firmware that broadcasts encrypted ANT messages the derailleur can decrypt and act upon. (Select BikeShifter custom board)

### Repo layout

- `DerailleurRxApp/`: Zephyr application for the derailleur receiver.
- `ShifterApp/`: Zephyr application for the shifter transmitter.

### ShifterApp overview

A wireless bike shifter transmitter that sends gear shift commands via encrypted ANT broadcast.

- Features:
  - Wireless gear shifting via encrypted ANT broadcast
  - Dual button control: SW0 shift up, SW1 shift down; LED feedback
  - Real-time logging (UART/RTT depending on board config)

- Button mapping:
  - SW0 → shift up (`0x01`), lights LED0
  - SW1 → shift down (`0x02`), lights LED1
- ANT channel (defaults matching the RX): Master, Public network, RF 66 (2466 MHz), Device Type 0x02, Trans Type 0x01, Period 8192 (4 Hz)
- Message format:
  - Bytes 0–6 reserved; Byte 7 carries command: `0x00` none, `0x01` up, `0x02` down
- Encryption:
  - Basic Request Mode, key `{03 01 04 01 05 09 02 06 05 03 05 08 09 07 09 03}`, device ID `{01 23 45 67}`, decimation rate 1
- Configuration snippet (`ShifterApp/prj.conf` typical):
  - `CONFIG_ANT=y`, `CONFIG_ANT_ENCRYPTED_CHANNELS=15`, `CONFIG_ANT_EVALUATION_KEY=y`, `CONFIG_ANT_ENCRYPTION_NUM_CHANNELS=1`, logging enabled
- Customizable Kconfig parameters: `CONFIG_RF_FREQ`, `CONFIG_ID_TRANS_TYPE`, `CONFIG_ID_DEV_TYPE`, `CONFIG_CHAN_PERIOD`

Refer to `ShifterApp/README_SHIFTER_TX.md` for full details and usage.


### Sample

The image below shows side-by-side RTT logs from the transmitter (left) and receiver (right) during button presses and encrypted RX events:

![WirelessShifter sample](./sample.jpg)


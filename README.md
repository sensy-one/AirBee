<a href="https://sensy-one.com/products/airbee-white"><picture><source media="(prefers-color-scheme: dark)" srcset=".github/logo-dark.svg"><img alt="Sensy-One" src=".github/logo-light.svg" height="40"></picture></a>

# AirBee

[![Firmware](https://img.shields.io/badge/firmware-v1.1.1-2EA44F?style=for-the-badge)](firmware/) [![Home Assistant](https://img.shields.io/badge/Home%20Assistant-ZHA%20%7C%20Z2M%20%7C%20BTHome%20%7C%20Matter-18BCF2?style=for-the-badge&logo=homeassistant&logoColor=white)](#get-started) [![Homey Pro](https://img.shields.io/badge/Homey%20Pro-app-7B61FF?style=for-the-badge)](https://homey.app/a/com.sensy-one/) [![Discord](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fdiscord.com%2Fapi%2Fv9%2Finvites%2FTB78Wprn66%3Fwith_counts%3Dtrue&query=%24.approximate_member_count&suffix=%20members&label=Discord&logo=discord&logoColor=white&color=5865F2&style=for-the-badge)](https://discord.com/invite/TB78Wprn66)

## Welcome

<p align="center"><img src="https://sensy-one.com/cdn/shop/files/AirBee_white_front_1.png?width=600" alt="AirBee" width="220"></p>

AirBee tells you when a room needs fresh air. It measures CO₂, temperature, humidity and air pressure and runs on a replaceable battery, so you can place it without a cable. You choose how it connects locally to Home Assistant and Homey Pro: Zigbee, Bluetooth LE (BTHome) or Matter over Thread.

This repository holds the firmware and the setup guide. For specifications, see the product page for the [AirBee (Black)](https://sensy-one.com/products/airbee-black) or the [AirBee (White)](https://sensy-one.com/products/airbee-white).

## Get started

### What you need

- AirBee and the battery that comes with it.
- One of these:
  - Zigbee: Home Assistant with ZHA or Zigbee2MQTT and a Zigbee coordinator, or Homey Pro with the [SENSY-ONE app](https://homey.app/a/com.sensy-one/).
  - Bluetooth LE: Home Assistant with a Bluetooth adapter or a Bluetooth proxy within range of AirBee, or Homey Pro with the SENSY-ONE app.
  - Matter over Thread: Home Assistant or Apple Home, plus a Thread border router.
  - Matter in Home Assistant: the [Matter integration](https://www.home-assistant.io/integrations/matter/) set up, and the Home Assistant Companion app on your phone.

AirBee uses one wireless mode at a time. A new AirBee starts in Zigbee mode. The LED stays off in normal use to save battery; it only lights up at start-up and when you use the button.

### 1. Power on

1. Fit the battery in AirBee, matching the + and − markings. Do not press the button while you insert the battery.
2. Watch the LED. It flashes four times in the colour of the wireless mode AirBee is in:
   - Yellow: Zigbee.
   - Blue: Bluetooth.
   - Purple: Matter.

To see the mode again later, short-press the button.

AirBee remembers its mode when you change the battery.

### 2. Connect to your network

A new AirBee starts in Zigbee mode. Choose Zigbee, Bluetooth or Matter here.

1. Hold the button. The LED steps through the colours in this order: yellow (Zigbee), blue (Bluetooth), purple (Matter), blinking green (firmware update), fast red blinking (reset).
2. Release the button when the LED shows the colour of the mode you want.
3. AirBee confirms your choice with four flashes. Its pairings for each mode are kept when you switch.

If you end up in update mode by mistake, remove the battery, wait a moment and insert it again. AirBee starts in its normal mode.

<details>
<summary>Optional: AirBee flashes red at start-up (Original firmware)</summary>

Red flashes mean the AirBee runs the Original firmware v1.0.1. It has Zigbee and Bluetooth only: red is Zigbee, blue is Bluetooth. A short press of the button does nothing.

To switch mode on the Original firmware:

1. Hold the button for about 5 seconds, until the LED flashes four times in the colour of the other mode: blue for Bluetooth, red for Zigbee.
2. Release the button straight away. If you keep holding, after about 12 seconds the Original firmware selects firmware update mode (green), and after about 20 seconds it selects a Zigbee reset (fast red blinking). AirBee switches mode and restarts.

To use Matter, update to the Universal firmware first, see [Firmware updates](#firmware-updates).

</details>

### 3. Add to Home Assistant

**ZHA**

AirBee must be in Zigbee mode. AirBee uses standard Zigbee measurement clusters, so no converter or quirk is needed. For help with ZHA, see the [ZHA documentation](https://www.home-assistant.io/integrations/zha/).

1. In Home Assistant, go to **Settings > Devices & services > Zigbee Home Automation** and select **Add device**.
2. Remove the battery, wait a moment and insert it again with the button released. AirBee starts looking for a network 1 second after start-up.
3. Wait until ZHA has finished the interview and shows the device as **SENSY-ONE AirBee**.
4. Check the entities. AirBee sends its first reading as soon as it has joined, then every 5 minutes: CO₂, temperature, humidity and pressure. Setup is complete.

If the network was not open in time, AirBee tries again after 5, 10 and 20 minutes and then every 30 minutes. To try again straight away, remove and reinsert the battery.

**Zigbee2MQTT**

AirBee must be in Zigbee mode. AirBee uses standard Zigbee measurement clusters, so no external converter is needed.

1. Make sure Zigbee2MQTT sends its devices to Home Assistant: turn on **Home Assistant integration** in Zigbee2MQTT and set up the [MQTT integration](https://www.home-assistant.io/integrations/mqtt/) on the same broker. See the [Zigbee2MQTT guide](https://www.zigbee2mqtt.io/guide/usage/integrations/home_assistant.html).
2. In Zigbee2MQTT, select **Permit join (All)**.
3. Remove the battery, wait a moment and insert it again with the button released.
4. Wait until Zigbee2MQTT has finished the interview and shows the device as model **AirBee** from **SENSY-ONE**. Zigbee2MQTT may list AirBee as not supported, with a generated definition. This is expected: the four measurements still appear.
5. Check the entities on the device page of AirBee in Home Assistant. The first reading arrives as soon as AirBee has joined, then every 5 minutes.
6. Turn **Permit join** off again. Setup is complete.

If the network was not open in time, AirBee tries again after 5, 10 and 20 minutes and then every 30 minutes. To try again straight away, remove and reinsert the battery.

**BTHome**

AirBee must be in Bluetooth mode. AirBee only broadcasts its readings in the BTHome format; there is nothing to pair. The [BTHome integration](https://www.home-assistant.io/integrations/bthome/) is built into Home Assistant.

1. Make sure Home Assistant has a working Bluetooth adapter or a Bluetooth proxy within range of AirBee.
2. Remove the battery, wait a moment and insert it again with the button released. AirBee broadcasts a first reading right after start-up.
3. In Home Assistant, go to **Settings > Devices & services**. AirBee appears under **Discovered** as a BTHome device.
4. Select **Add** and confirm.
5. Check the entities. AirBee broadcasts new readings every 5 minutes. Setup is complete.

If AirBee is not discovered, check that it flashes blue at start-up and move the Bluetooth adapter or proxy closer.

**Matter**

AirBee must be in Matter mode. Several Matter controllers can share the same AirBee. Which measurements appear depends on the controller; Apple Home may show fewer.

1. Make sure a Thread border router is on, for example a HomePod mini or an Apple TV with Thread. Keep AirBee and your phone close to it during setup.
2. Switch AirBee to Matter mode: hold the button and release it at purple.
3. Short-press the button. This opens a pairing window for 5 minutes.
4. In the Home Assistant Companion app, go to **Settings > Devices & services > Add device > Add Matter device** and scan the QR code below, or enter the setup code **3497-011-2332**. Your phone needs the Thread credentials of your border router, see [Thread in Home Assistant](https://www.home-assistant.io/integrations/thread/).

   [![AirBee Matter QR code, setup code 3497-011-2332](docs/images/matter-pairing-label.svg)](docs/images/matter-pairing-label.svg)
5. Wait until Home Assistant shows AirBee with its CO₂, temperature, humidity and pressure readings. Setup is complete.

If the pairing window has closed, short-press the button again.

### 4. Add to Homey Pro

AirBee must be in Zigbee or Bluetooth mode.

1. Install the [SENSY-ONE app](https://homey.app/a/com.sensy-one/) on your Homey Pro.
2. In the Homey app, go to **Devices**, select **+** and choose **SENSY-ONE**, then **AirBee Zigbee** or **AirBee BLE**, matching the mode of AirBee.
3. When Homey starts searching, remove the battery, wait a moment and insert it again with the button released:
   - Zigbee: AirBee joins straight away and Homey adds it.
   - Bluetooth: AirBee broadcasts straight away. Select the **AirBee BLE** device in the list and confirm.
4. Wait for the first reading. AirBee reports every 5 minutes. Setup is complete.

In Zigbee mode, if the network was not open in time, AirBee tries again after 5, 10 and 20 minutes and then every 30 minutes. To try again straight away, remove and reinsert the battery.

### Optional steps

<details>
<summary>Optional: Add to Apple Home</summary>

AirBee must be in Matter mode. Apple Home may show fewer measurements than other controllers.

1. Make sure a Thread border router is on, for example a HomePod mini or an Apple TV with Thread. Keep AirBee and your phone close to it during setup.
2. Switch AirBee to Matter mode: hold the button and release it at purple.
3. Short-press the button. This opens a pairing window for 5 minutes.
4. In Apple Home, tap **+ > Add Accessory**, then scan the QR code below, or enter the setup code **3497-011-2332**. See [Apple's guide](https://support.apple.com/en-us/102135).

   [![AirBee Matter QR code, setup code 3497-011-2332](docs/images/matter-pairing-label.svg)](docs/images/matter-pairing-label.svg)
5. Wait until Apple Home shows AirBee with its readings.

If the pairing window has closed, short-press the button again.

</details>

<details>
<summary>Optional: Reset and pair again</summary>

When you move AirBee to another Zigbee network or another Matter controller.

A reset does not clear the CO₂ calibration.

On the Universal firmware v1.1.1, a reset clears the pairings of the mode AirBee is in:

1. Choose the mode you want to reset (Zigbee or Matter).
2. Hold the button through all the colours and release it at fast red blinking. AirBee clears the pairings of that mode and restarts. In Bluetooth mode a reset only restarts AirBee.
3. Pair it again as in [step 3](#3-add-to-home-assistant) or [step 4](#4-add-to-homey-pro), or in Apple Home.

On the Original firmware v1.0.1, a reset always clears the Zigbee network data:

1. Open joining on the new coordinator.
2. Hold the button for about 20 seconds, past the four flashes and the green flashes, until the LED blinks red fast, then release it.
3. AirBee clears its Zigbee network data and restarts in Zigbee mode, even if it was in Bluetooth mode, and looks for a network.

Switching between Zigbee and Bluetooth does not clear the Zigbee network data, so AirBee rejoins the same network when you switch back.

</details>

<details>
<summary>Optional: Calibrate CO₂ outdoors</summary>

AirBee calibrates itself against fresh air. Use this only if the readings look offset.

Calibrate only in clean, stable outdoor air.

1. Place AirBee outdoors, away from people, open doors, traffic and anything that burns fuel.
2. Remove the battery and wait a moment.
3. Hold the button while you insert the battery. Release it when the LED starts alternating red and blue.
4. Leave AirBee alone for about 10 minutes. It takes a series of readings and then calibrates. It sends no data during calibration and the button does nothing.
5. Read the result. Solid green means success, solid red means calibration failed. The LED stays on until you remove the battery.
6. Remove the battery, wait a moment and insert it again with the button released. AirBee starts in its stored wireless mode with the new calibration.

If the result is red, bring AirBee back into stable outdoor air and run the calibration again.

</details>

## Firmware updates

> [!WARNING]
> Keep the AirBee powered until it has restarted on the new firmware.

New firmware is published in [`firmware/`](firmware/). There is one file for each firmware:

- Universal firmware v1.1.1, with Zigbee, Bluetooth LE and Matter over Thread: [AirBee-update-v1.1.1.gbl](firmware/v1.1.1/AirBee-update-v1.1.1.gbl) ([checksum](firmware/v1.1.1/SHA256SUMS)).
- Original firmware v1.0.1, with Zigbee and Bluetooth LE: [AirBee-update-v1.0.1.gbl](firmware/v1.0.1/AirBee-update-v1.0.1.gbl) ([checksum](firmware/v1.0.1/SHA256SUMS)).

### Update with Simplicity Connect

AirBee updates over Bluetooth with the Silicon Labs Simplicity Connect app. It only accepts firmware signed by Sensy-One. This works from any wireless mode.

Update mode lasts 5 minutes from the moment you enter it, including the upload, so connect and start the upload straight away. If time runs out, AirBee restarts; enter update mode again and retry.

1. Open the `.gbl` file you want on GitHub and save it on your phone with **Download raw file**.
2. Install Simplicity Connect for [Android](https://play.google.com/store/apps/details?id=com.siliconlabs.bledemo) or [iOS](https://apps.apple.com/us/app/simplicity-connect/id1030932759).
3. Put AirBee in update mode. Hold the button and release it at the green flashes (on the Original firmware, after about 12 seconds). The green LED then blinks once per second while update mode is active.
4. In Simplicity Connect, open **Scan** and connect to **AirBee DFU**.
5. Tap **OTA Firmware**. Set **Type** to **Partial** and **Mode** to **Reliability**.
6. Select the `.gbl` file as the **Application** file and tap **Upload**. Keep your phone close to AirBee.
7. Wait until the upload has finished. Keep the battery in AirBee until it has restarted on the new firmware. AirBee restarts within 3 seconds of a verified upload and starts in its stored wireless mode.

If an upload is interrupted, enter update mode again and upload the signed `.gbl` file again. Select only `.gbl` files, never BIN, ELF or S37 files. Silicon Labs explains the app in its [OTA guide](https://docs.silabs.com/bluetooth/11.1.2/bluetooth-bootloading-firmware-upgrade/using-simplicity-connect-for-ota-dfu).

---

Questions or ideas? Join the community on Discord or open an [issue](../../issues).

[![Join our Discord](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fdiscord.com%2Fapi%2Fv9%2Finvites%2FTB78Wprn66%3Fwith_counts%3Dtrue&query=%24.approximate_member_count&suffix=%20members&label=Join%20our%20Discord&logo=discord&logoColor=white&color=5865F2&style=for-the-badge)](https://discord.com/invite/TB78Wprn66)

[sensy-one.com](https://sensy-one.com) · [Licence](LICENSE.txt)

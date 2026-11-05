# SENSY-ONE AirBee

Ultra-low-power air quality sensor for **Home Assistant**, **Homey Pro** and
**Apple Home**, with selectable Zigbee, Bluetooth Low Energy or Matter over
Thread connectivity.

![Sensy-One AirBee](docs/images/airbee-front.png)

AirBee measures CO₂, temperature, relative humidity and atmospheric pressure
every five minutes. It uses the pressure reading to compensate the CO₂ sensor.

### Smart Home Compatibility

| Platform | Connection | Integration |
|---|---|---|
| Home Assistant | Zigbee | [Zigbee2MQTT](#zigbee2mqtt) or [ZHA](#zha) |
| Home Assistant | Bluetooth LE | [BTHome](#home-assistant-with-bluetooth-le-bthome) |
| Homey Pro | Zigbee or Bluetooth LE | [SENSY-ONE app in the Homey App Store](https://homey.app/en-nl/app/com.sensy-one/SENSY-ONE/test/) |
| Home Assistant | Matter over Thread | [Matter integration](#matter-home-assistant-homey-pro-and-apple-home) and a reachable Thread border router |
| Homey Pro with Thread | Matter over Thread | [Homey's built-in Matter support](#matter-home-assistant-homey-pro-and-apple-home) |
| Apple Home | Matter over Thread | [Home app](#matter-home-assistant-homey-pro-and-apple-home) and a compatible Thread network |

The Zigbee and BLE integrations provide CO₂, temperature, humidity and pressure measurements.
AirBee uses one wireless mode at a time and can join one Zigbee network at a time.
In Matter mode, the firmware exposes all four measurements and a CO₂ derived
Air Quality category. Which sensors appear depends on the controller; Apple
Home may show fewer measurements. Matter requires the universal firmware.

Key features:

- Selectable Zigbee, Bluetooth Low Energy or Matter over Thread connectivity
- Home Assistant support through Zigbee2MQTT, ZHA or BTHome
- Homey Pro support through the SENSY-ONE app, with Zigbee and Bluetooth LE
- Apple Home support through Matter, with sharing across multiple Matter apps
- Five-minute CO₂, temperature, humidity and pressure measurements
- Pressure compensation for CO₂ measurements
- Automatic CO₂ baseline calibration
- Manual outdoor-air calibration when needed
- Signed Bluetooth firmware updates without programming hardware

## Getting Started

1. Insert a **SAFT LS17500 3.6 V battery**, following the + and − markings.
   AirBee starts automatically. Leave the button released while inserting the
   battery; holding it during startup starts CO₂ calibration.
2. With Universal, the startup colour shows the mode: **yellow for Zigbee**,
   **blue for Bluetooth** or **purple for Matter**. A new device starts in Zigbee.
3. Use the button controls below to select a wireless mode, then follow the
   connection steps for your platform below.

### Button Controls

> **Original firmware v1.0.1  different button controls**
> Your AirBee supports Zigbee and Bluetooth and uses different button controls.
> Expand **Original firmware controls** below.

<details>
<summary><strong>Original firmware controls v1.0.1</strong></summary>

| Button action | What happens |
|---|---|
| Hold and release at four **red or blue flashes** | Switch between Zigbee and Bluetooth |
| Keep holding and release at **green flashes** | Start firmware update |
| Keep holding until **fast red blinking**, then release | Clear Zigbee pairing and restart |
| Short press | No action |
| Hold while inserting the battery; release when red and blue alternate | Start outdoor-air calibration |

At startup, **red flashes mean Zigbee** and **blue flashes mean Bluetooth**.
Install Universal for Matter and the colour selection described below.

</details>

For **Universal v1.1.1**, keep the button pressed and **release at the colour
for what you want to do**:

| Release at | Action |
|---|---|
| **Yellow** | Zigbee |
| **Blue** | Bluetooth LE / BTHome |
| **Purple** | Matter over Thread |
| **Blinking green** | Firmware update |
| **Fast red blinking** | Reset the current mode |

The colours appear in this order while you keep holding. To choose Matter,
keep holding through yellow and blue, then release at purple. Four flashes
confirm your selection.

**Short press:** show the current mode with four flashes. In Matter mode, this
also opens a five-minute pairing window.

AirBee remembers your mode and pairings when you switch modes or change the
battery. Keep it in Matter mode to use Home Assistant, Homey and Apple Home
together. The LED stays off during normal operation.

Reset applies to the mode you were using before the press. It clears that
mode's Zigbee or Matter pairings; Bluetooth only restarts. CO₂ calibration is
kept. For outdoor-air calibration, see [CO₂ Calibration](#co₂-calibration).

### Home Assistant with Zigbee

Use either Zigbee2MQTT or ZHA with a compatible Zigbee coordinator. Start pairing
in your chosen integration:

#### Zigbee2MQTT

Open Zigbee2MQTT and enable **Permit join**. To make measurements appear in
Home Assistant, enable Zigbee2MQTT's **Home Assistant discovery** and set up the
[MQTT integration](https://www.home-assistant.io/integrations/mqtt/) in Home
Assistant using the same MQTT broker. See the
[Zigbee2MQTT setup guide](https://www.zigbee2mqtt.io/guide/usage/integrations/home_assistant.html).

#### ZHA

In Home Assistant, open **Settings > Connectivity > Zigbee > Add device**.
If ZHA is not set up yet, follow the
[ZHA setup guide](https://www.home-assistant.io/integrations/zha/).

#### Pair AirBee

1. Enable joining as described above for your integration.
2. Select **Zigbee (yellow)**. If AirBee is already powered on, remove the
   battery, wait a moment and reinsert it with the button released.
3. AirBee searches for a network automatically. Wait for the interview to finish,
   then name the device and assign it to a room in Home Assistant.

If AirBee was previously paired, follow [Reset & Re-pair](#reset--re-pair) below.
Allow up to five minutes for measurements to appear.

### Reset & Re-pair

To move AirBee to another Zigbee network:

1. Select **Zigbee** by releasing the button at **yellow**.
2. Enable pairing on your Zigbee coordinator.
3. Hold the button through the mode colours and green update indication.
   Release at **fast red blinking**.
4. AirBee restarts in Zigbee mode and searches for a network.

### Home Assistant with Bluetooth LE (BTHome)

1. Make sure Home Assistant's Bluetooth integration is set up with a working
   Bluetooth adapter or Bluetooth proxy.
2. Select **Bluetooth (blue)** using the button.
3. In Home Assistant, open **Settings > Devices & services** and add the
   discovered **BTHome** device. No Bluetooth pairing or pairing reset is needed.

[BTHome](https://www.home-assistant.io/integrations/bthome/) is built into Home
Assistant; no custom integration is required.

Place AirBee where room air can reach the sensor and allow up to five minutes
for measurements to appear. The LED stays off during normal operation to save
power. A short button press does not trigger a measurement.

### Connect with Homey Pro

1. Open [SENSY-ONE in the Homey App Store](https://homey.app/en-nl/app/com.sensy-one/test/)
   and select **Install App**. Sign in and choose your Homey Pro.
2. In Homey, go to **Devices, Add device, SENSY-ONE** and choose **AirBee Zigbee**
   or **AirBee BLE**, matching your sensor's wireless mode.

The app is under review by Homey, but you can already install and use it through
the test link above. The App Store warning means the review is still pending.

### Matter: Home Assistant, Homey Pro and Apple Home

> **Matter over Thread beta, not officially Matter-certified.**
> SENSY-ONE is offering this beta to gauge customer interest and collect feedback.
> Tell us how it works for you through [GitHub Issues](https://github.com/sensy-one/AirBee/issues).

Choose Matter to use the same AirBee in Home Assistant, Homey and Apple Home.
**Leave AirBee in Matter mode when using these apps together.**

#### First Pairing

1. Make sure a compatible **Thread border router** is available, such as Homey
   Pro with Thread, HomePod mini or a compatible Apple TV with Thread. Keep
   AirBee and your phone near the border router during setup.
2. Hold the button and release at **purple** to select **Matter**.
3. Press the button briefly to open a five-minute pairing window.
4. Add a new Matter device in one app and scan the QR, or enter
   **3497-011-2332** (**34970112332** without separators).
5. Wait for the app to confirm that AirBee has been added. Allow up to five
   minutes for measurements to appear.

###

<a href="docs/images/matter-pairing-label.svg"><img src="docs/images/matter-pairing-label.svg" alt="AirBee Matter QR code and setup code 3497-011-2332" width="176" height="197"></a>

| App | Add AirBee |
|---|---|
| Home Assistant | Use the Companion app: **Settings > Connectivity > Matter > Add device > No, it's new** |
| Homey Pro | **Devices > New device > Matter > Connect via Homey Pro** |
| Apple Home | **> Add Accessory**, then scan the QR or enter the setup code |

Use this QR or setup code for the first pairing of an unpaired AirBee running
the universal firmware.

Official setup instructions: [Home Assistant](https://www.home-assistant.io/integrations/matter/#adding-a-matter-device-to-home-assistant),
[Homey](https://support.homey.app/hc/en-us/articles/9075551662108-Add-a-Matter-device-to-Homey),
[Apple Home](https://support.apple.com/en-us/102135).

If AirBee is not found, check that it is in Matter mode and that the Thread
border router is on. Move closer and briefly press the button to reopen the
pairing window.

## Measurements and Accuracy

| Measurement | Sensor | Sensor range | Typical accuracy |
|---|---|---:|---:|
| CO₂ | [Senseair Sunrise](https://senseair.com/product/sunrise/) | 0–10,000 ppm | ±30 ppm + 3% of reading |
| Temperature | [Sensirion SHT45](https://sensirion.com/products/catalog/SHT45) | −40 to 125 °C | ±0.1 °C |
| Relative humidity | [Sensirion SHT45](https://sensirion.com/products/catalog/SHT45) | 0–100 %RH | ±1.0 %RH |
| Pressure | [Bosch BMP581](https://www.bosch-sensortec.com/products/environmental-sensors/pressure-sensors/bmp581/) | 300–1,250 hPa | ±30 Pa absolute at 300–1,100 hPa and −5 to 65 °C; ±6 Pa relative at 700–1,100 hPa and 15 to 55 °C |

Published resolution:

- CO₂: 1 ppm
- Temperature: 0.01 °C
- Relative humidity: 0.01 %RH
- Pressure: 1 hPa

Temperature is transmitted in degrees Celsius. A smart-home frontend can display
the same measurement in Fahrenheit.

## Power and Battery Life

AirBee is designed for the **SAFT LS17500**, a 3.6 V lithium-thionyl-chloride
battery with **3,600 mAh** nominal capacity, with one measurement cycle every
five minutes.

| Wireless mode | Average current | No self-discharge | 1% self-discharge per year |
|---|---:|---:|---:|
| Zigbee | **14.74 µA** | **27.88 years** | **≈24.58 years** |
| Bluetooth LE | **12.44 µA** | **33.04 years** | **≈28.53 years** |
| Matter over Thread | **15.86 µA** | **25.91 years** | **≈23.03 years** |

### Performance Test

- [Zigbee - 14.74 µA average over 5 hours](docs/images/airbee-zigbee-power-test-5h.png)
- [Bluetooth LE - 12.44 µA average over 5 hours](docs/images/airbee-ble-power-test-5h.png)
- [Matter over Thread - 15.86 µA average over 5 hours](docs/images/airbee-matter-power-test-5h.png)

## Wireless Connectivity

### Zigbee

AirBee operates as a sleepy end device and publishes standard Zigbee Cluster
Library measurements:

| Cluster | ID |
|---|---:|
| Basic | `0x0000` |
| Identify | `0x0003` |
| Temperature Measurement | `0x0402` |
| Pressure Measurement | `0x0403` |
| Relative Humidity Measurement | `0x0405` |
| Carbon Dioxide Concentration Measurement | `0x040D` |

- Model: `AirBee`
- Manufacturer: `SENSY-ONE`

No manufacturer-specific measurement payload or custom Zigbee stack is used.

### Bluetooth Low Energy

Bluetooth mode works with Home Assistant through its built-in
[BTHome integration](https://www.home-assistant.io/integrations/bthome/).
No custom integration or pairing is needed.

AirBee sends CO₂, temperature, humidity and pressure using
[BTHome v2](https://bthome.io/). Allow up to five minutes for the next broadcast.

### Matter over Thread

Matter mode operates as a sleepy Thread end device and exposes CO₂,
temperature, relative humidity, atmospheric pressure and a CO₂-based Air Quality
category. The displayed sensors depend on the app. Multiple Matter controllers
can share the same device without switching wireless mode.

Bluetooth is used during Matter setup. Normal Matter communication uses Thread;
it does not use BTHome advertisements or Zigbee. A reachable Thread network is
needed for ongoing connectivity.

## CO₂ Calibration

AirBee uses automatic CO₂ baseline calibration with a fresh-air reference of
430 ppm. Calibration is retained between measurements, even while the CO₂ sensor
is powered down.

For installation or service, AirBee also provides a protected outdoor-air
calibration:

1. Place AirBee outdoors, away from people, open doors, combustion sources and
   traffic exhaust.
2. Remove the battery and wait a moment.
3. Hold the button while inserting the battery. Calibration starts immediately;
   release the button when the LED starts **pulsing white**.
4. Leave AirBee undisturbed outdoors while the Sunrise takes repeated
   stabilization measurements and calibrates, which takes approximately ten
   minutes.
5. A solid green LED confirms success; a solid red LED indicates that
   calibration failed. The result remains visible until power is removed.
6. Remove the battery, wait a moment and reinsert it with the button released.
   AirBee starts in its previously selected wireless mode.

Only use this procedure when AirBee is exposed to clean, stable outdoor air. Do
not calibrate indoors, near a person breathing onto the sensor, close to a road,
or near combustion equipment.

## Firmware Updates

Update AirBee wirelessly over Bluetooth Low Energy with Silicon Labs
Simplicity Connect.

Choose the update for your AirBee:

| Firmware | File |
|---|---|
| Universal **v1.1.1** — Zigbee, Bluetooth LE and Matter over Thread | [AirBee-update-v1.1.1.gbl](firmware/v1.1.1/AirBee-update-v1.1.1.gbl) |
| Original **v1.0.1** — Zigbee and Bluetooth LE | [AirBee-update-v1.0.1.gbl](firmware/v1.0.1/AirBee-update-v1.0.1.gbl) |

1. Save the chosen `.gbl` file on your phone. On GitHub, use **Download raw file**.
2. Install Silicon Labs Simplicity Connect for
   [Android](https://play.google.com/store/apps/details?id=com.siliconlabs.bledemo)
   or [iOS](https://apps.apple.com/us/app/simplicity-connect/id1030932759).
3. Hold the AirBee button through the mode colours and release at **blinking
   green**.
4. Open **Scan** in Simplicity Connect and connect to **AirBee DFU**.
5. Tap **OTA Firmware**. Set **Type** to **Partial** and **Mode** to **Reliability**.
6. Select the chosen `.gbl` file as the **Application** and tap **Upload**. Keep
   your phone close to AirBee until it restarts.

The LED continues to blink green while AirBee is in firmware-update mode.
AirBee verifies the update and restarts automatically within a few seconds,
only firmware digitally signed by SENSY-ONE is accepted. Never remove the battery while an update is in progress.

Use **Partial**: these files update the application and retain the existing
updater. Do not select BIN, ELF or S37 files in the mobile updater. If no update
is completed, the updater restarts after approximately five minutes; an
interrupted upload can leave the application incomplete and require uploading
the signed GBL again. See [Silicon Labs' OTA instructions](https://docs.silabs.com/bluetooth/11.1.2/bluetooth-bootloading-firmware-upgrade/using-simplicity-connect-for-ota-dfu).

## Hardware

| Function | Component |
|---|---|
| Wireless MCU | Silicon Labs MGM240PA22VNA3 |
| CO₂ | Senseair Sunrise |
| Temperature and humidity | Sensirion SHT45-AD1F-R2 |
| Atmospheric pressure | Bosch BMP581 |
| Battery | SAFT LS17500, 3.6 V, 3,600 mAh Li-SOCl₂ |

The [BTHome license statement](docs/license-statement-bthome.pdf) is included in this repository.

## Let's Connect

- Questions or need help? Join our [Discord community](https://discord.gg/TB78Wprn66).
- Found a bug or have an idea? Open an [issue on GitHub](https://github.com/sensy-one/AirBee/issues).

# Greenhouse IoT Monitoring

This prototype helps greenhouse staff decide which pot to inspect. An ESP32 in Wokwi reads two simulated moisture inputs and publishes them over MQTT. Node-RED validates the readings and exposes them through a JSON API. The HTML dashboard shows the latest values, timestamps, trends and suggested checks.

## Development iterations

| Stage | Change and reason | Test or evidence |
| --- | --- | --- |
| Baseline | Built a two-pot Node-RED dashboard to flag readings below 35. | Node-RED Inject tests used readings of 25 and 55 to exercise both statuses. |
| Iteration 1 | Added the 0–100 demo scale and explained the Check soil threshold after P01 asked for clearer guidance. | P01 followed the current Check soil alert for Pot B when its row appeared second. |
| Iteration 2 | Explained the 30-second freshness rule and labelled old values Last known. | In the retest, P01 distinguished Pot A’s current 55 from Pot B’s outdated 25 and said they would verify Pot B before watering. |
| Iteration 3 | Added the Wokwi ESP32 simulation, MQTT delivery, a JSON API and the custom HTML dashboard following lecturer feedback. | The Wokwi Serial Monitor showed MQTT publication and the Node-RED API returned recent values for both pots. |

This table records development work carried out before the repository was created.

## Live demonstration

1. Start Node-RED and run the ESP32 simulation in Wokwi.
2. Open the local dashboard at http://127.0.0.1:1880/greenhouse-live and select **Live Wokwi readings**.
3. Turn Pot B’s control below 35. Its card should show **Check soil**.
4. Stop the simulation for about 35 seconds to show **Reading outdated**, then restart it to restore fresh readings.
5. Show the JSON response at http://127.0.0.1:1880/api/greenhouse-live.

The 0–100 scale is for simulation. A physical trial would use calibrated probes and a threshold suited to the growing medium.

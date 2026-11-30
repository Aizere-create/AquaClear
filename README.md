# AquaClear
"AquaClear" is a community-powered web app for tracking the quality of water sources in a region. Users measure water parameters such as turbidity, pH, and conductivity with low-cost sensors and share the results on a map. Our prototype demonstrates the full workflow with a turbidity sensor.
# Website
You can visit the website through: https://aizere-create.github.io/AquaClear/. You can search nearby water source or select one, and add their measurments to the shares map. Also, if you have self-made turbidity sensor, you can connect via bluetooth and submit your results automatically through the "Measure turbidity" section.
# Hardware
A hardware device that submits measurements to the website automatically over Bluetooth. Components are used: esp32, ts-300b, 2 x 10 kΩ resistors. You can check schematics here:
[Schematic_AquaClear_2026-12-01 (1).pdf](https://github.com/user-attachments/files/35638757/Schematic_AquaClear_2026-12-01.1.pdf)

Also, using breadboard:
<img width="950" height="492" alt="image" src="https://github.com/user-attachments/assets/e362c702-5835-4920-be1e-b57c1dfca07e" />

The last result:
<img width="1177" height="1600" alt="image" src="https://github.com/user-attachments/assets/b334ae41-d32d-47d0-9a7d-64b115f91003" />
<img width="1200" height="1600" alt="image" src="https://github.com/user-attachments/assets/ec9c6f51-b3f8-4e3c-8556-6c2e1562dff5" />

Notice: microcontroller you use should have bluetooth connection feature in it.
# Credits
Sources that I used (thank you everyone, it helped me a lot!):
1. https://www.teachmemicro.com/esp32-turbidity-sensor/
2. https://www.hackster.io/lucasfernando/build-a-water-quality-analyzer-from-esp32-dd317a
3. https://randomnerdtutorials.com/esp32-web-bluetooth/

# Station IoT de surveillance de température

TP Wokwi : un ESP32 lit la température et l'humidité d'un capteur DHT22,
signale l'état avec deux LED, et publie les mesures en MQTT sur HiveMQ.

## Liens Wokwi

- Partie A : https://wokwi.com/projects/482679094959706113
- Partie B : https://wokwi.com/projects/482679987223626753

## Fonctionnement (partie B)

- Mesure affichée toutes les 2 secondes dans le moniteur série.
- 20 à 30 °C : LED verte. Au-dessus de 30 °C : LED rouge et message d'alerte.
- Le bouton bascule entre le mode normal et le mode test d'alerte.
- Publication MQTT sur `broker.hivemq.com:1883`, topic `iotmonitor/Oussama44/temperature`.

## Contenu

- `partie-A/` : LED clignotante, lecture du DHT22, publication MQTT
- `partie-B/` : projet complet
- `captures/` : captures d'écran

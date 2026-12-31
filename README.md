# ESP32 İstanbul Hava Durumu LED Göstergesi

ESP32 ile `wttr.in` API'sinden İstanbul'un güncel sıcaklık ve hava durumu verilerini JSON olarak çekip, sıcaklığa göre RGB/tekli LED'leri yakan basit bir IoT projesi.

## Özellikler
- 60 saniyede bir `http://wttr.in/Istanbul?format=j1` üzerinden veri güncelleme
- Sıcaklık eşiklerine göre LED göstergesi:
  - `< 10 °C`: Mavi LED (Soğuk)
  - `10 °C – 25 °C`: Sarı LED (Ilık)
  - `>= 25 °C`: Kırmızı LED (Sıcak)
- Bağlantı/JSON hatası durumunda LED ile hata bildirimi ve seri monitörde detaylı hava durumu çıktısı

## Donanım Bağlantıları
| LED | ESP32 Pini |
| --- | --- |
| Kırmızı (Sıcak) | GPIO 25 |
| Sarı (Ilık) | GPIO 26 |
| Mavi (Soğuk) | GPIO 27 |

## Kurulum
1. Arduino IDE'de `ArduinoJson` kütüphanesini yükleyin.
2. `istanbul_hava_led/istanbul_hava_led.ino` içindeki `YOUR_WIFI_SSID` ve `YOUR_WIFI_PASSWORD` alanlarını kendi ağ bilgilerinizle güncelleyin.
3. Kodu ESP32'ye yükleyip `115200` baud hızında seri monitörü açın.

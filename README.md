# Self Trolley Billing System (S-KART)

An IoT-based smart shopping trolley built with **ESP8266 NodeMCU** and **RFID** technology to automate retail item scanning and real-time billing, eliminating long checkout queues[cite: 8].

---

## 📌 Overview
Traditional barcode billing forces customers to wait in long queues and leaves them unaware of their total bill until reaching the checkout counter[cite: 8, 12]. **S-KART** solves this by integrating an RFID reader and a 16x2 I2C LCD display directly onto the shopping trolley[cite: 8]. 

* **Add Items:** Scanning a product's RFID tag reads its unique ID (UID), fetches its price, and adds it to the running total on the LCD screen[cite: 13].
* **Remove Items:** Rescanning an already added item's RFID tag deducts its price and updates the total bill in real time[cite: 19].

---

## ⚙️ System Architecture
```text
[RFID Card/Tag] ──► [RFID Reader (RC522)] ──► [ESP8266 NodeMCU] ──► [I2C Module] ──► [16x2 LCD Display]
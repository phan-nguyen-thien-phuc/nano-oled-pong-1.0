# Nano OLED Pong 1.0 🏓

Hello readers — and potentially fellow electrical, mechanical, and mechatronics engineers or engineering enthusiasts!  
This is my very first finished Arduino project, so I am really stoked to share it and make the whole thing fully open-source!

If you are an employer or a recruiter, please have fun looking around (and consider hiring 😉). If you are a hobbyist or maker like I am today (29.11.2026) and want to build your own version, please go for it — I would definitely love that!

---

## 🛠️ Components Used

* **1x** Standard Breadboard
* **1x** Arduino Nano
* **1x** SSD1306 0.96-inch OLED Display (I2C module)
* **2x** Tactile 4-pin pushbuttons, `6 x 6 x 4.3 mm` *(I personally prefer small and compact buttons)*
* **10+** Male-to-male jumper cables or solid core wires

---

## 🔌 Finished Build & Wiring

<img width="1442" height="517" alt="Finished breadboard build" src="https://github.com/user-attachments/assets/858548f6-e48d-46dc-8247-97681d044d46" />

> **Note:** For the very initial button test, I didn't plug in the display yet (see the demo videos), as I verified the OR-logic first using the Nano's onboard `L` LED. The final Pong code runs smoothly right away with the OLED plugged in.

### Connections in Words

* **Power Rails (Arduino Nano):**
  * `Nano GND` $\rightarrow$ Breadboard minus (`-`)
  * `Nano 5V` $\rightarrow$ Breadboard plus (`+`)
* **Buttons** *(straddling the center channel of the breadboard)*:
  * **Left button** top-left leg $\rightarrow$ `Nano D2`
  * **Left button** top-right leg $\rightarrow$ Breadboard minus (`-`)
  * **Right button** top-left leg $\rightarrow$ `Nano D3`
  * **Right button** top-right leg $\rightarrow$ Breadboard minus (`-`)
* **OLED Display (I2C):**
  * `OLED GND` $\rightarrow$ Breadboard minus (`-`)
  * `OLED VCC` $\rightarrow$ Breadboard plus (`+`)
  * `OLED SCL` $\rightarrow$ `Nano A5`
  * `OLED SDA` $\rightarrow$ `Nano A4`

---

## 🎮 How It Works & Features

* **Simple 2-Button Controls:** Hold the left (`D2`) or right (`D3`) button to steer the paddle; press **both buttons together** on the Game Over screen to restart.
* **Angle-Based Deflection:** Where the ball hits your paddle matters — hitting dead-center sends it straight back up, while catching it near the edges gives it a sharp angle for trick shots.
* **Anti-Phasing Collision:** Checks paddle boundary crossings between frames so the ball never tunnels through the paddle.
* **RAM-Friendly Rendering:** Uses U8g2's page-buffer constructor (`_1_`) so everything runs reliably on the Arduino Nano's 2 KB of SRAM without memory issues.

---

## 💻 Software & Setup

1. Install the **Arduino IDE** (or PlatformIO).
2. Open the Library Manager and install **`U8g2`** by oliver.
3. Open the sketch from the `src/` folder.
4. Select **Arduino Nano** as your board (if using a clone, you may need *Processor: ATmega328P (Old Bootloader)*) and hit **Upload**.

*(Tip: If your 0.96" OLED uses an `SH1106` driver instead of `SSD1306`, just swap the commented constructor line at the top of the sketch.)*

---

## 📂 Repository Structure

```text
nano-oled-pong-1.0/
├── src/                             # Arduino sketches (.ino)
    ├── 01_or_led_test
        ├── 01_or_led_test.ino
    ├── 02_or_oled_hello
        ├── 02_or_oled_hello.ino
    ├── 03_oled_pong_demo
        ├── 03_oled_pong_demo.ino
├── 01_or_led_test_demo.mp4          # Demo videos in the root directory
├── 02_or_oled_hello_demo.mp4
├── 03_oled_pong_demo.mp4
└── README.md
```

---

## 🎥 Demo Videos

Check out the clips in the repository root to see the progression from the initial button OR-logic test to the playable OLED Pong game!

---

For more inquiries, please contact me via LinkedIn: https://www.linkedin.com/in/phuc-phan-473995388/ or via Email: thienphuc.phan@outlook.com

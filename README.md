# Car PS2 Analog Controller (L293D Shield)

Điều khiển xe robot dùng tay cầm PS2 (cần Analog) với Arduino Uno và L293D Motor Driver Shield V1.

## Phần cứng cần có

- 1x Arduino Uno R3
- 1x L293D Motor Driver Shield V1 (dùng IC 74HC595 + 2x L293D)
- 1x Tay cầm PS2 không dây kèm đầu thu (receiver)
- 2 động cơ giảm tốc DC (TT motor)
- Nguồn riêng cho động cơ ( 2 pin 18650 nối tiếp) và nguồn cho Arduino dùng chung

## Sơ đồ chân

### 1. Đầu thu PS2 -> Arduino (qua các chân còn trống trên Shield)

L293D Motor Shield V1 đã dùng các chân số `3, 4, 5, 6, 7, 8, 9, 10, 11, 12` cho động cơ và servo, nên đầu thu PS2 nối vào nhóm chân Analog (dùng như chân digital). Đối chiếu lại 4 dòng `#define` ở đầu file `Car_PS2_L293DShield_ControlByAnalog.ino` nếu bạn cắm khác:

| Chân đầu thu PS2 | Chân Arduino | Ghi chú |
| :--- | :--- | :--- |
| `DAT` (Data) | `A0` | Chỉnh theo code nếu khác |
| `CMD` (Command) | `A1` | Chỉnh theo code nếu khác |
| `ATT` / `SEL` (Attention) | `A2` | Chỉnh theo code nếu khác |
| `CLK` (Clock) | `A3` | Chỉnh theo code nếu khác |
| `VCC` | `3.3V` hoặc `5V` | Xem mức áp ghi trên module thu |
| `GND` | `GND` | Nối chung mass với Arduino |

### 2. Động cơ DC -> Cọc đấu trên L293D Shield

| Cọc trên Shield | Vị trí động cơ |
| :--- | :--- |
| `M1`, `M2` | Bánh bên trái (hoặc 1 động cơ nếu xe 2 bánh) |
| `M3`, `M4` | Bánh bên phải (hoặc 1 động cơ nếu xe 2 bánh) |
| `EXT_PWR` (`+M` / `GND`) | Nguồn pin ngoài cho động cơ (tháo jumper `PWR` khi cấp nguồn riêng) |

## Thư viện cần cài

Cài cả hai thư viện sau trong Arduino IDE (hoặc thêm vào `lib/` nếu dùng PlatformIO):

1. **Adafruit Motor Shield library** (`AFMotor.h`, bản V1 — không phải V2)
   - Trong Arduino IDE: mở **Sketch -> Include Library -> Manage Libraries...**, tìm `Adafruit Motor Shield library` (bản 1.x) và bấm **Install**.
2. **PS2X_lib** (thư viện đọc tay cầm PS2 của Bill Porter)
   - Tải file `.zip` từ GitHub (`madsci1016/Arduino-PS2X`), sau đó vào **Sketch -> Include Library -> Add .ZIP Library...** và chọn file vừa tải.

## Cách nạp code

1. Tải repo này về máy hoặc clone bằng Git:
   ```bash
   git clone https://github.com
   ```
2. Mở file `Car_PS2_L293DShield_ControlByAnalog.ino` bằng Arduino IDE.
3. Kiểm tra lại 4 chân `DAT`, `CMD`, `ATT`, `CLK` và các kênh `M1`–`M4` trong code cho khớp với mạch thật.
4. Chọn **Tools -> Board -> Arduino Uno** và chọn đúng cổng **Port**.
5. Rút nguồn động cơ ngoài (hoặc kê cao bánh xe) rồi bấm **Upload**.
6. Cấp nguồn lại cho xe, bật tay cầm PS2 và bật chế độ **Analog** (đèn LED đỏ trên tay cầm sáng) trước khi đẩy cần điều khiển.

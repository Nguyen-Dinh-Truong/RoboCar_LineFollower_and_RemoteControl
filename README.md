# Robot Arduino - Dò Line & Điều Khiển PS2

## 1. Xe Dò Line 

Xe tự động bám theo vạch kẻ đen, dùng **5 cảm biến IR** (A0–A4) đọc tín hiệu và điều chỉnh hướng di chuyển theo từng tổ hợp trạng thái cảm biến.

**Phần cứng:**
- 2 động cơ DC — điều khiển qua cầu H (pin 7–11)
- 5 cảm biến hồng ngoại IR (A0–A4)
- Cảm biến siêu âm HC-SR04 (tránh vật cản, pin 2–3)
- Công tắc khởi động (pin 13)

**Logic chính:**
- Đọc 5 IR → xác định xe lệch trái/phải/giữa → gọi hàm `trai()`, `phai()`, `dithang()`, `t_trai()`, `t_phai()`
- Dùng timer thay `delay()` để không block loop
- Khi gặp vật cản < 5cm: giảm tốc đi lại sát bậc thang → tăng tốc vượt qua
- Mất toàn bộ line → dừng hẳn

---

## 2. Xe Điều Khiển PS2 

Xe điều khiển bằng tay cầm PS2, tích hợp cánh tay robot (5 servo), lazer và cơ cấu gắp bóng.

**Phần cứng:**
- 2 động cơ DC — điều khiển qua cầu H (pin 3–8)
- 5 servo (pin 9–13) — cánh tay robot
- Lazer (pin 2) — bật/tắt bằng nút Square
- Tay cầm PS2 (SPI, chân A0–A3)

**Điều khiển:**

| Nút | Chức năng |
|-----|-----------|
| Joystick trái (LY) | Tiến / lùi |
| Joystick phải (RX) | Xoay trái / phải |
| ✕ (Green) | Bật chế độ **nâng tay** (servo2 nâng lên) |
| ◯ (Blue) | Bật chế độ **gắp bóng** (servo3 hạ xuống) |
| ▲ (Pink) | Bật/tắt lazer |
| ● (Red) | Kích servo4 — cơ cấu hất bóng |
| D-Pad | Điều chỉnh góc servo2, servo3 theo mode |
| R1 / L1 | Điều khiển servo1 (xoay ngang) |
| L2 / R2 | Điều chỉnh servo5 |

**Lưu ý:** Khi bật mode gắp (Blue), tốc độ xe tự giảm xuống để thao tác chính xác hơn.

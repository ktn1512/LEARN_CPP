# Bài tập thao tác bit (Bitwise)

Tài liệu mô tả yêu cầu của bộ bài tập thao tác bit trong file `bitwise.cpp`. Mục tiêu là luyện cách sử dụng toán tử bitwise để thao tác trực tiếp trên dữ liệu nhị phân, quản lý trạng thái thiết bị và đọc/ghi các trường trong thanh ghi.

## Phần 1: Thao tác bit cơ bản

### Bài 1–3: Toán tử bitwise
Thực hành các toán tử:
- AND (`&`)
- OR (`|`)
- XOR (`^`)
- NOT (`~`)
- Dịch trái (`<<`) và dịch phải (`>>`)

### Bài 4: Đặt bit
Viết hàm nhận con trỏ đến thanh ghi 8-bit và vị trí bit, đặt bit đó thành `1`. Các bit còn lại phải được giữ nguyên.

### Bài 5: Xóa bit
Viết hàm xóa bit tại vị trí được chỉ định, đưa bit đó về `0` và giữ nguyên các bit còn lại.

### Bài 6: Đảo và đọc bit
- Đảo trạng thái bit tại vị trí được chỉ định: `0` thành `1`, `1` thành `0`.
- Đọc và trả về trạng thái của bit tại vị trí được chỉ định.
- Viết hàm xóa toàn bộ bit của thanh ghi.

## Phần 2: Thuật toán bitwise

### Bài 7: Kiểm tra lũy thừa của 2
Viết hàm kiểm tra một số nguyên không dấu 32-bit có phải lũy thừa của 2 hay không.

Yêu cầu:
- Không sử dụng hàm toán học.
- Không sử dụng vòng lặp thông thường.
- Xử lý đúng trường hợp đầu vào bằng 0.

### Bài 8: Đếm bit 1
Viết hàm đếm số bit có giá trị `1` trong một số nguyên không dấu 32-bit.

Yêu cầu: không sử dụng hàm hỗ trợ đếm bit có sẵn.

### Bài 9: Đảo thứ tự bit
Viết hàm đảo ngược thứ tự 8 bit của một biến `uint8_t`.

Ví dụ:

```text
Input : 11101010
Output: 01010111
```

Yêu cầu: không chuyển dữ liệu sang chuỗi để xử lý.

### Bài 10: So sánh hai số bằng XOR
Viết hàm kiểm tra hai số nguyên 8-bit có khác nhau đúng một bit hay không.

Gợi ý: XOR hai số để tìm các vị trí bit khác nhau, sau đó kiểm tra số bit `1` trong kết quả.

## Phần 3: Quản lý trạng thái thiết bị

### Bài 11: Quản lý 8 thiết bị bằng một byte

Sử dụng một biến `uint8_t` để lưu trạng thái của 8 thiết bị:

| Bit | Thiết bị |
|---:|---|
| 0 | GPS |
| 1 | IMU |
| 2 | BARO |
| 3 | MAG |
| 4 | MOTOR 1 |
| 5 | MOTOR 2 |
| 6 | MOTOR 3 |
| 7 | MOTOR 4 |

Quy ước:
- Bit bằng `1`: thiết bị đang bật.
- Bit bằng `0`: thiết bị đang tắt.

Viết các hàm:
- Bật một thiết bị.
- Tắt một thiết bị.
- Kiểm tra trạng thái của một thiết bị.
- Tắt toàn bộ thiết bị.
- Đảo trạng thái đồng thời của nhóm động cơ MOTOR 1 đến MOTOR 4.

## Phần 4: Đọc và ghi thanh ghi

### Bài 12: Đọc các trường của thanh ghi 8-bit

Thanh ghi có cấu trúc:

| Trường | Vị trí bit | Ý nghĩa |
|---|---|---|
| Mode | 7–6 | `00`: Idle, `01`: Normal, `10`: Sleep, `11`: Reserved |
| Speed | 5–4 | `00`: Low, `01`: Medium, `10`: High, `11`: Maximum |
| Enable | 3 | `0`: Disable, `1`: Enable |
| Priority | 2–1 | `00`: Low, `01`: Medium, `10`: High, `11`: Critical |
| Interrupt | 0 | `0`: Disable, `1`: Enable |

Viết hàm đọc và trả về giá trị của từng trường:
- `get_mode()`
- `get_speed()`
- `get_enable()`
- `get_priority()`
- `get_interrupt()`

Lưu ý: kết quả cần được dịch về đúng vị trí bit thấp trước khi trả về.

### Bài 13: Ghi các trường của thanh ghi

Viết các hàm để cập nhật riêng từng trường Mode, Speed, Enable, Priority và Interrupt.

Yêu cầu:
- Xóa giá trị cũ của trường cần cập nhật.
- Ghi giá trị mới vào đúng vị trí bit.
- Không làm thay đổi các trường khác.
- Kiểm tra miền giá trị đầu vào trước khi cập nhật.

## Chạy chương trình

Biên dịch bằng trình biên dịch C++:

```bash
g++ -std=c++17 -Wall -Wextra -o bitwise bitwise.cpp
./bitwise
```

Chương trình trong `bitwise.cpp` có hàm `main()` để chạy thử các nhóm chức năng và in kết quả dưới dạng nhị phân bằng `std::bitset<8>`.


#include <iostream>
#include <stdint.h>
#include <bitset>

using namespace std;

/*=========== PHẦN 1: THAO TÁC BIT CƠ BẢN ==============*/

/*
Bài 1-3: Thực hiện các phép AND, OR, XOR, NOT, SHIFT.
Viết hàm đặt bit, xóa bit, đảo bit, đọc bit và xóa toàn bộ bit.
*/

void setbit(uint8_t *reg, uint8_t bit)
{
    if (bit > 8)
        return;
    *reg |= (1 << bit);
}

void clearbit(uint8_t *reg, uint8_t bit)
{
    if (bit > 8)
        return;
    *reg &= ((1 << bit) ^ 0xff);
}

void clearallbit(uint8_t *reg)
{
    *reg = 0;
}

void togglebit(uint8_t *reg, uint8_t bit)
{
    if (bit > 8)
        return;
    *reg ^= ~((1 << bit) ^ 0xff);
}

uint8_t readbit(uint8_t *reg, uint8_t bit)
{
    if (bit > 8)
        return -1;

    if ((*reg & (1 << bit)) == 0)
    {
        return 0;
    }
    return 1;
}

/*=============== PHẦN 2: THUẬT TOÁN BITWISE ================*/

/*
Bài 7: Kiểm tra số nguyên 32-bit có phải lũy thừa của 2 hay không.
Không sử dụng vòng lặp thông thường và hàm toán học.
*/

bool ispowtwo(uint32_t n)
{
    if (n = 1)
        return false;
    int i = sizeof(n) * 8 - 1;
    int dem = 0;

lap:
    if (i < 0)
        goto end;
    if ((((n >> i)) & 1) == 1)
        dem += 1;
    i--;
    goto lap;
end:
    if (dem == 1)
    {
        return true;
    }
    else
        return false;
}

/*
Bài 8: Đếm số lượng bit 1 trong số nguyên 32-bit.
Không sử dụng hàm hỗ trợ đếm bit.
*/

uint32_t numbit1(uint32_t n)
{
    int i = sizeof(n) * 8;
    int dem = 0;

lap:
    if (i < 0)
        goto end;
    if ((((n >> i)) & 1) == 1)
        dem += 1;
    i--;
    goto lap;
end:
    return dem;
}

/*
Bài 9: Đảo ngược thứ tự 8 bit của một số nguyên uint8_t.
Không sử dụng chuỗi để thực hiện đảo bit.
*/

uint8_t reversebit(uint8_t n)
{
    uint8_t reg = 0b0;
    for (int i = 0; i < 8; i++)
    {
        reg = (reg << 1) | (n & 1);
        n >>= 1;
    }
    return reg;
}

/*
Bài 10: Kiểm tra hai số nguyên có khác nhau đúng một bit hay không.
Sử dụng phép XOR và hàm kiểm tra lũy thừa của 2.
*/

bool isdiff1bit(uint8_t a, uint8_t b)
{
    uint8_t diff = a ^ b;
    uint8_t dem = 0;
    for (int i = 0; i < 8; i++)
    {
        if (((diff >> i) & 1) == 1)
            dem += 1;
    }
    if (dem == 1)
    {
        return true;
    }
    return false;
}

/*=========== PHẦN 3: QUẢN LÝ TRẠNG THÁI THIẾT BỊ ===============*/

/*
Bài 11: Quản lý trạng thái 8 thiết bị bằng một biến uint8_t.
Viết hàm bật, tắt, kiểm tra và đảo trạng thái các thiết bị.
Bit 0-3 là cảm biến, bit 4-7 là động cơ.
*/

enum DEVICE
{
    GPS,
    IMU,
    BARO,
    MAG,
    MOTOR1,
    MOTOR2,
    MOTOR3,
    MOTOR4
};

void enable_device(uint8_t *status, uint8_t device_bit)
{
    *status |= (1 << device_bit);
}

void disable_device(uint8_t *status, uint8_t device_bit)
{
    *status &= ~(1 << device_bit);
}

bool is_device_enabled(uint8_t *status, uint8_t device_bit)
{
    if (*status & (1 << device_bit))
    {
        return true;
    }
    return false;
}

void disable_all(uint8_t *status)
{
    *status = 0;
}

void toggle_all_mortor(uint8_t *status)
{
    for (int i = MOTOR1; i <= MOTOR4; i++)
    {
        *status ^= (1 << i);
    }
}

/*=========== PHẦN 4: ĐỌC VÀ GHI THANH GHI ===============*/

/*
Bài 12: Trích xuất các trường Mode, Speed, Enable, Priority,
Interrupt từ thanh ghi 8-bit bằng phép toán bitwise.
*/

/*
Mode      7–6: 00 Idle, 01 Normal, 10 Sleep, 11 Reserved
Speed     5–4: 00 Low, 01 Medium, 10 High, 11 Maximum
Enable       3: 0 Disable, 1 Enable
Priority   2–1: 00 Low, 01 Medium, 10 High, 11 Critical
Interrupt    0: 0 Disable, 1 Enable
*/

uint8_t get_mode(uint8_t reg)
{
    return (reg >> 6 & 0b11);
}

uint8_t get_speed(uint8_t reg)
{
    return (reg >> 4 & 0b11);
}

uint8_t get_enable(uint8_t reg)
{
    return reg >> 3 & 0b1;
}

uint8_t get_priority(uint8_t reg)
{
    return reg >> 1 & 0b11;
}

uint8_t get_interrupt(uint8_t reg)
{
    return reg & 1;
}

/*
Bài 13: Ghi giá trị vào từng trường của thanh ghi 8-bit.
Chỉ thay đổi trường được yêu cầu và giữ nguyên các trường còn lại.
*/

void set_mode(uint8_t *reg, uint8_t mode)
{
    if (mode > 3)
        return;
    *reg &= ~(0x3 << 6);
    *reg |= mode << 6;
}

void set_speed(uint8_t *reg, uint8_t speed)
{
    if (speed > 3)
        return;
    *reg &= ~(0x3 << 4);
    *reg |= speed << 4;
}

void set_enable(uint8_t *reg, uint8_t enable)
{
    if (enable > 1)
        return;
    *reg &= ~(1 << 3);
    *reg |= enable << 3;
}

void set_priority(uint8_t *reg, uint8_t priority)
{
    if (priority > 3)
        return;
    *reg &= ~(0x3 << 1);
    *reg |= priority << 1;
}

void set_interrupt(uint8_t *reg, uint8_t interrupt)
{
    if (interrupt > 1)
        return;
    *reg &= ~0b1;
    *reg |= interrupt;
}

/*==================== MAIN: CHẠY THỬ ====================*/

int main()
{
    cout << "========== BAI 1-6: THAO TAC BIT ==========\n";

    uint8_t reg1 = 0b10101010;

    cout << "Gia tri ban dau: " << bitset<8>(reg1) << endl;

    setbit(&reg1, 2);
    cout << "Set bit 2:       " << bitset<8>(reg1) << endl;

    clearbit(&reg1, 3);
    cout << "Clear bit 3:     " << bitset<8>(reg1) << endl;

    togglebit(&reg1, 7);
    cout << "Toggle bit 7:    " << bitset<8>(reg1) << endl;

    cout << "Read bit 2:      " << (int)readbit(&reg1, 2) << endl;

    clearallbit(&reg1);
    cout << "Clear all:       " << bitset<8>(reg1) << endl;

    cout << "\n========== BAI 7-8: DEM BIT ==========\n";

    uint32_t n1 = 16;
    uint32_t n2 = 11;

    cout << "16 la luy thua cua 2: "
         << boolalpha << ispowtwo(n1) << endl;

    cout << "10 la luy thua cua 2: "
         << ispowtwo(10) << endl;

    cout << "So bit 1 cua 11: "
         << numbit1(n2) << endl;

    cout << "\n========== BAI 9: REVERSE BIT ==========\n";

    uint8_t n3 = 0b11101010;

    cout << "Input:  " << bitset<8>(n3) << endl;
    cout << "Output: " << bitset<8>(reversebit(n3)) << endl;

    cout << "\n========== BAI 10: SO SANH BIT ==========\n";

    uint8_t a = 0b1010;
    uint8_t b = 0b1011;

    cout << "A: " << bitset<8>(a) << endl;
    cout << "B: " << bitset<8>(b) << endl;

    cout << "Khac nhau dung 1 bit: "
         << isdiff1bit(a, b) << endl;

    cout << "\n========== BAI 11: QUAN LY THIET BI ==========\n";

    uint8_t device_status = 0b00001111;

    cout << "Ban dau: "
         << bitset<8>(device_status) << endl;

    enable_device(&device_status, MOTOR1);
    cout << "Bat MOTOR1: "
         << bitset<8>(device_status) << endl;

    enable_device(&device_status, MOTOR3);
    cout << "Bat MOTOR3: "
         << bitset<8>(device_status) << endl;

    disable_device(&device_status, GPS);
    cout << "Tat GPS: "
         << bitset<8>(device_status) << endl;

    toggle_all_mortor(&device_status);
    cout << "Toggle motors: "
         << bitset<8>(device_status) << endl;

    cout << "IMU enabled: "
         << is_device_enabled(&device_status, IMU) << endl;

    cout << "MOTOR1 enabled: "
         << is_device_enabled(&device_status, MOTOR1) << endl;

    disable_all(&device_status);
    cout << "Tat tat ca: "
         << bitset<8>(device_status) << endl;

    cout << "\n========== BAI 12: DOC THANH GHI ==========\n";

    uint8_t REG = 0b10110111;

    cout << "REG:       " << bitset<8>(REG) << endl;
    cout << "Mode:      " << (int)get_mode(REG) << endl;
    cout << "Speed:     " << (int)get_speed(REG) << endl;
    cout << "Enable:    " << (int)get_enable(REG) << endl;
    cout << "Priority:  " << (int)get_priority(REG) << endl;
    cout << "Interrupt: " << (int)get_interrupt(REG) << endl;

    cout << "\n========== BAI 13: GHI THANH GHI ==========\n";

    uint8_t REG2 = 0b10110111;

    cout << "Ban dau: "
         << bitset<8>(REG2) << endl;

    set_mode(&REG2, 1);
    cout << "Set Mode = 1: "
         << bitset<8>(REG2) << endl;

    set_speed(&REG2, 0);
    cout << "Set Speed = 0: "
         << bitset<8>(REG2) << endl;

    set_enable(&REG2, 0);
    cout << "Set Enable = 0: "
         << bitset<8>(REG2) << endl;

    set_priority(&REG2, 2);
    cout << "Set Priority = 2: "
         << bitset<8>(REG2) << endl;

    set_interrupt(&REG2, 0);
    cout << "Set Interrupt = 0: "
         << bitset<8>(REG2) << endl;

    cout << "Gia tri cuoi cung: "
         << bitset<8>(REG2) << endl;

    return 0;
}

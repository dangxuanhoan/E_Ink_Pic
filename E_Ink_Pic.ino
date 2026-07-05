#include <GxEPD2_3C.h>
#include "img.h"

// --- Cấu hình Pin ESP32-C3 ---
#define E_BUSY 0
#define E_RST  1
#define E_DC   3
#define E_CS   2
#define E_CLK  7
#define E_MOSI 6

GxEPD2_3C<GxEPD2_290_Z13c, GxEPD2_290_Z13c::HEIGHT> display(GxEPD2_290_Z13c(E_CS, E_DC, E_RST, E_BUSY));

// --- QUẢN LÝ DANH SÁCH ẢNH ---
const int TOTAL_IMAGES = 3; // Số lượng ảnh bạn có
int currentIndex = 0;       // Chỉ số ảnh đang hiển thị

// Danh sách các mảng ảnh đen
const uint8_t* black_images[] = { img_black1, img_black2, img_black3 };
// Danh sách các mảng ảnh đỏ
const uint8_t* red_images[] = { img_red1, img_red2, img_red3 };

// --- HÀM VẼ (GIỮ NGUYÊN LOGIC CŨ) ---
void drawPicture(const uint8_t* black_bits, const uint8_t* red_bits) {
    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        // Vẽ Đỏ (3 lớp)
        for (int i = 0; i < 3; i++) {
            display.drawBitmap((i == 1 ? 1 : 0), (i == 2 ? 1 : 0), red_bits, 296, 128, GxEPD_RED);
        }
        // Vẽ Đen (4 lớp)
        for (int i = 0; i < 4; i++) {
            int dx = (i == 1 || i == 3) ? 1 : 0;
            int dy = (i == 2 || i == 3) ? 1 : 0;
            display.drawBitmap(dx, dy, black_bits, 296, 128, GxEPD_BLACK);
        }
    } while (display.nextPage());
}

void setup() {
    SPI.begin(E_CLK, -1, E_MOSI, E_CS);
    display.init(115200, true, 200, false);
    display.setRotation(1);
}

void loop() {
    // 1. Vẽ hình hiện tại dựa trên currentIndex
    drawPicture(black_images[currentIndex], red_images[currentIndex]);

    // 2. Đưa màn hình vào chế độ ngủ để bảo vệ
    display.hibernate();

    // 3. Đợi 10 giây
    delay(10000);

    // 4. Tăng chỉ số hình ảnh lên 1
    currentIndex++;
    
    // Nếu vượt quá số ảnh hiện có thì quay về ảnh 0
    if (currentIndex >= TOTAL_IMAGES) {
        currentIndex = 0;
    }

    // 5. Đánh thức màn hình cho lần vẽ tiếp theo
    display.init(115200, false, 200, false);
}
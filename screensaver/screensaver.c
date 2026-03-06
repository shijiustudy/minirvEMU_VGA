#include <am.h>
#include <klib-macros.h>

// 定义一个足够大的缓冲区。400 * 300 = 120000 个像素
// 定义为全局变量，避免在函数内部占用过多的栈空间
static uint32_t pixel_buffer[400 * 300];

void draw(uint32_t color) {
  // 1. 将整个缓冲区的颜色设置为目标颜色
  for (int i = 0; i < 400 * 300; i++) {
    pixel_buffer[i] = color;
  }

  // 2. 将缓冲区的内容写入到屏幕
  // 参数说明：
  // x: 0, y: 0 (从左上角开始画)
  // pixels: pixel_buffer (颜色数据来源)
  // w: 400, h: 300 (画多大的矩形)
  // sync: true (画完后立即刷新屏幕，不然可能看不到变化)
  io_write(AM_GPU_FBDRAW, 0, 0, pixel_buffer, 400, 300, true);
}

int main() {
  ioe_init(); 
  while (1) {
    draw(0x000000ff); // 蓝色：RGB中的B为全满
  }
  return 0;
}


#include <am.h>
#include <klib.h>
#include <klib-macros.h>

// 屏幕分辨率
#define W 400
#define H 300

// 预定义的 8 种目标颜色
uint32_t colors[] = {
  0x000000, 0xff0000, 0x00ff00, 0x0000ff, 
  0xffff00, 0xff00ff, 0x00ffff, 0xffffff
};

// 显存缓冲区，防止栈溢出
static uint32_t fb[W * H];

// 辅助函数：将颜色刷满屏幕
void update_screen(uint32_t color) {
  for (int i = 0; i < W * H; i++) fb[i] = color;
  io_write(AM_GPU_FBDRAW, 0, 0, fb, W, H, true);
}

int main() {
  ioe_init();

  uint32_t cur_c = colors[0]; // 初始颜色
  int step = 100;             // 每轮渐变分 100 步
  uint32_t interval = 10;     // 默认每步间隔 10ms

  while (1) {
    // 1. 随机选择一个目标颜色
    uint32_t target_c = colors[rand() % 8];

    // 拆分当前颜色分量
    int r1 = (cur_c >> 16) & 0xff;
    int g1 = (cur_c >> 8) & 0xff;
    int b1 = (cur_c) & 0xff;

    // 拆分目标颜色分量
    int r2 = (target_c >> 16) & 0xff;
    int g2 = (target_c >> 8) & 0xff;
    int b2 = (target_c) & 0xff;

    // 2. 执行一轮渐变
    for (int i = 0; i <= step; i++) {
      // 线性插值计算当前步的 RGB
      int r = r1 + i * (r2 - r1) / step;
      int g = g1 + i * (g2 - g1) / step;
      int b = b1 + i * (b2 - b1) / step;
      uint32_t draw_c = (r << 16) | (g << 8) | b;

      update_screen(draw_c);

      // 3. 处理按键输入
      AM_INPUT_KEYBRD_T ev = io_read(AM_INPUT_KEYBRD);
      if (ev.keycode == AM_KEY_ESCAPE) return 0; // 按下 ESC 退出

      // 如果有按键按下（且不是 ESC），则加速（间隔变短）
      uint32_t wait_time = (ev.keycode != AM_KEY_NONE && ev.keydown) ? interval / 5 : interval;

      // 4. 时钟控制：等待一段时间
      uint64_t start = io_read(AM_TIMER_UPTIME).us;
      while (io_read(AM_TIMER_UPTIME).us - start < wait_time * 1000); 
    }

    cur_c = target_c; // 这一轮结束，当前颜色变为目标颜色
  }

  return 0;
}

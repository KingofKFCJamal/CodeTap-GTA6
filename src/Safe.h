#pragma comment(lib, "gdi32.lib")
// Match the safe LCD and twelve sloping key borders in a small central crop.
int detect(unsigned *pixels) {
  auto g = [&](int x, int y) { return int((pixels[y * 512 + x] >> 8) & 255); };
  int best = 0, key = -2;
  int bx = 0, by = 0, br = 0, margin = 0, winner = -1;
  for (int rise : {0, 4, 8, 12, 17})
    for (int dy = -30; dy <= 30; dy += 2)
      for (int dx = -44; dx <= 44; dx += 2) {
        bool wide = rise != 17;
        int green = 0;
        for (int j = -60; j <= 60; j += 10) {
          unsigned p =
              pixels[((wide ? 74 : 147) + dy + j * rise / (wide ? 80 : 58)) *
                         512 +
                     (wide ? 316 : 211) + dx + j];
          int v = (p >> 8) & 255;
          green += v > int(p & 255) + 5 && v > int((p >> 16) & 255) + 5;
        }
        if (green < 8)
          continue;
        int sum = 0, hi = 0, second = 0, idx = -1, count = 0;
        for (int i = 0; i < 12; i++) {
          int x = (wide ? 226 : 153) + dx + (wide ? 81 : 58) * (i % 3),
              y = (wide ? 121 : 173) + dy + rise * (i % 3) +
                  (wide ? 45 : 38) * (i / 3);
          int score = 0;
          for (int j = -15; j <= 15; j += 5)
            for (int sign : {-1, 1}) {
              int b = y + j * rise / (wide ? 80 : 58) + sign * (wide ? 15 : 13);
              int peak = 0;
              for (int k = -3; k <= 3; k++)
                peak = max(peak, g(x + j, b + k));
              score += peak - g(x + j, b - sign * 7);
            }
          count += score > 220;
          sum += score;
          if (score > hi) {
            second = hi;
            hi = score;
            idx = i;
          } else
            second = max(second, score);
        }
        if (count >= 10 && sum > best) {
          best = sum;
          bx = dx;
          by = dy;
          br = rise;
          margin = hi - second;
          winner = idx;
          key = hi > second + 190 ? idx : -1;
        }
      }
  if (best > 18000) {
    int first = 0, second = 0, cell = -1;
    bool wide = br != 17;
    for (int i = 0; i < 12; i++) {
      int x = (wide ? 226 : 153) + bx + (wide ? 81 : 58) * (i % 3);
      int y =
          (wide ? 121 : 173) + by + br * (i % 3) + (wide ? 45 : 38) * (i / 3);
      int light = 0;
      for (int j = -16; j <= 16; j += 2)
        for (int side : {-1, 1}) {
          int b = y + j * br / (wide ? 80 : 58) + side * (wide ? 15 : 13);
          for (int t = -6; t <= 6; t++)
            light += max(0, g(x + j, b + t) - 140);
        }
      if (light > first) {
        second = first;
        first = light;
        cell = i;
      } else
        second = max(second, light);
    }
    return first > second * 1.22 ? cell : -1;
  }
  if (best && key < 0) {
    int brightest = 0, runner = 0, cell = -1;
    bool wide = br != 17;
    for (int i = 0; i < 12; i++) {
      int x = (wide ? 226 : 153) + bx + (wide ? 81 : 58) * (i % 3);
      int y =
          (wide ? 121 : 173) + by + br * (i % 3) + (wide ? 45 : 38) * (i / 3);
      int lum = 0;
      for (int xx = -6; xx <= 6; xx++)
        for (int yy = -6; yy <= 6; yy++)
          lum = max(lum, g(x + xx, y + yy));
      if (lum > brightest) {
        runner = brightest;
        brightest = lum;
        cell = i;
      } else
        runner = max(runner, lum);
    }
    if (cell == winner && brightest >= 135 && brightest - runner >= 18 &&
        margin + 4 * (brightest - runner) >= 115)
      key = cell;
  }
  return key;
}
int scan(HWND h) {
  RECT rc{};
  if (!GetClientRect(h, &rc) || rc.bottom < 480)
    return -2;
  int side = rc.bottom * 512 / 1440;
  POINT pt{(rc.right - side) / 2, (rc.bottom - side) / 2};
  if (!ClientToScreen(h, &pt))
    return -2;
  HDC src = GetDC(nullptr);
  if (!src)
    return -2;
  HDC dc = CreateCompatibleDC(src);
  BITMAPINFO b{};
  b.bmiHeader = {sizeof(BITMAPINFOHEADER), 512, -512, 1, 32, BI_RGB};
  void *data = nullptr;
  HBITMAP bmp = CreateDIBSection(src, &b, DIB_RGB_COLORS, &data, nullptr, 0);
  int result = -2;
  if (dc && bmp && data) {
    auto old = SelectObject(dc, bmp);
    if (StretchBlt(dc, 0, 0, 512, 512, src, pt.x, pt.y, side, side, SRCCOPY)) {
      GdiFlush();
      result = detect((unsigned *)data);
    }
    SelectObject(dc, old);
  }
  if (bmp)
    DeleteObject(bmp);
  if (dc)
    DeleteDC(dc);
  ReleaseDC(nullptr, src);
  return result;
}
int action(int pos, int digit) {
  int dest = digit ? digit - 1 : 10;
  if (pos / 3 != dest / 3)
    return pos / 3 < dest / 3 ? VK_DOWN : VK_UP;
  if (pos != dest)
    return pos < dest ? VK_RIGHT : VK_LEFT;
  return VK_RETURN;
}

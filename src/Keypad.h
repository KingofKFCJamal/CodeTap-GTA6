ULONGLONG flashUntil;
void keypad(ULONGLONG now) {
  RECT rc{};
  float u = .5625f;
  if (GetClientRect(window, &rc) && rc.right > 0)
    u = float(rc.bottom) / rc.right;
  const float left = 1 - .316f * u, top = .257f;
  auto box = [&](float x, float y, float w, float h, unsigned c) {
    drawRect(left + x * u / 1000, top + y / 1000, w * u / 1000, h / 1000, c);
  };
  auto tile = [&](float x, float y, float w, float h, unsigned c) {
    box(x + 5, y, w - 10, 2, c);
    box(x + 2, y + 2, w - 4, 3, c);
    box(x, y + 5, w, h - 10, c);
    box(x + 2, y + h - 5, w - 4, 3, c);
    box(x + 5, y + h - 2, w - 10, 2, c);
  };
  auto label = [&](string s, float x, float y, float h, unsigned c,
                   int align = 1) {
    drawText(s.c_str(), left + x * u / 1000, top + y / 1000, h / 1000, c,
             align);
  };
  const unsigned ink = 0x0B1420FF, mint = 0x66F3C6FF, white = 0xF3F8FFFF,
                 gray = 0xADBDCEFF;
  tile(-3, 3, 290, 489, 0x00000055);
  tile(0, 0, 284, 486, 0x465665FF);
  tile(1, 1, 282, 484, 0x101925FC);
  for (int i = 0; i < 9; i++)
    box(19 + 7 * (i % 3), 21 + 7 * (i / 3), 5, 5, i == 4 ? white : mint);
  label("CODETAP", 48, 20, 19, white, 0);
  label(!safe                               ? "NO LOCK"
        : selected < 0 || selected != prior ? "SCANNING"
        : playing                           ? "SENDING"
                                            : "READY",
        265, 23, 14, mint, 2);
  tile(18, 57, 248, 75, 0x070F19FF);
  size_t sent = 0;
  if (playing && indexKey <= code.size())
    sent = indexKey;
  int hot = -1;
  if (playing && sent)
    hot = code[sent - 1] - '0';
  if (!playing && !code.empty() && now < flashUntil)
    hot = code.back() - '0';
  int n = int(code.size());
  if (!n)
    label("_   _   _   _", 142, 74, 27, gray);
  float pitch = n <= 6 ? 34.f : 222.f / n;
  float font = n <= 6 ? 36.f : n <= 10 ? 25.f : 18.f;
  for (int i = 0; i < n; i++)
    label(code[i] + string(), 142 + (i - (n - 1) * .5f) * pitch,
          93 - font * .55f, font, playing && i < int(sent) ? mint : white);
  float progress = safe && !playing ? 0
                   : playing        ? float(sent) / n
                             : float(expiry > now ? expiry - now : 0) / 4000;
  box(26, 126, 232, 2, 0x273848FF);
  if (progress > 0)
    box(26, 126, 232 * (progress > 1 ? 1 : progress), 2, mint);
  for (int i = 0; i < 12; i++) {
    int col = i % 3, row = i / 3,
        digit = row == 3 ? (col == 1 ? 0 : -1) : row * 3 + col + 1;
    float x = 18 + 85 * col, y = 149 + 66 * row;
    bool lit = digit >= 0 && digit == hot,
         send = i == 11 && safe && n >= 1 && !playing;
    unsigned bg = lit      ? mint
                  : send   ? 0x17483FFF
                  : i == 9 ? 0x392835FF
                           : 0x243245FF;
    tile(x, y, 78, 58, bg);
    if (digit >= 0)
      label(to_string(digit), x + 39, y + 13, 28, lit ? ink : white);
    else
      label(i == 9 ? "BKSP" : "AUTO", x + 39, y + 20, 15,
            i == 9 ? 0xFFACBAFF
            : send ? mint
                   : gray);
  }
  box(18, 423, 248, 1, 0x354256FF);
  label(playing ? to_string(sent) + " / " + to_string(n) + " digits"
        : safe  ? (n == 4 && expiry < now + 10000 ? "Auto send" : "Safe keypad")
                : "Waiting for keypad",
        18, 443, 15, gray, 0);
  label(playing ? "F2  Stop" : "F2  Close", 266, 443, 15, gray, 2);
}

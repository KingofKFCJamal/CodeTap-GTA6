#include <cassert>
#include <string>
#include <windows.h>
using namespace std;
#include "Safe.h"
unsigned pix[512 * 512];
#include "RunnerKeys.h"
int main() {
  RunnerKeys keys;
  assert(keys.output(VK_RETURN)==VK_RETURN);
  keys.confirm=VK_SPACE;
  keys.up='W';
  assert(keys.output(VK_RETURN)==VK_SPACE && keys.output(VK_UP)=='W');
  assert(keys.output(VK_RIGHT)==VK_RIGHT);
  assert(detect(pix) == -2);
  for (int a = 0; a < 12; a++) {
    for (int y = 0; y < 512; y++)
      for (int x = 0; x < 512; x++)
        pix[y * 512 + x] =
            abs(y - 147 - (x - 211) * 3 / 10) < 14 ? 0x354833 : 0x303030;
    for (int i = 0; i < 12; i++)
      for (int j = -21; j <= 21; j++)
        for (int sign : {1, -1})
          for (int t = -1; t <= 1; t++)
            pix[(173 + 17 * (i % 3) + 38 * (i / 3) + j * 3 / 10 + sign * 13 +
                 t) *
                    512 +
                153 + 58 * (i % 3) + j] = i == a ? 0xcccccc : 0x666666;
    assert(detect(pix) == a);
    for (int shift : {-16, 0, 14}) {
      for (int y = 0; y < 512; y++)
        for (int x = 0; x < 512; x++)
          pix[y * 512 + x] = abs(y - 74 - shift - (x - 316 - shift) / 10) < 19
                                 ? 0x354833
                                 : 0x303030;
      for (int i = 0; i < 12; i++)
        for (int j = -28; j <= 28; j++)
          for (int sign : {1, -1})
            for (int t = -1; t <= 1; t++)
              pix[(117 + shift + 9 * (i % 3) + 46 * (i / 3) + j / 10 +
                   sign * 15 + t) *
                      512 +
                  236 + shift + 79 * (i % 3) + j] =
                  i == a ? 0xcccccc : 0x666666;
      assert(detect(pix) == a);
    }
    for (string s : {"1641", "6682", "4881", "0123456789"}) {
      int p = a;
      for (char c : s) {
        int m = 0;
        for (;;) {
          int k = action(p, c - '0');
          if (k == VK_RETURN)
            break;
          p += (k == VK_DOWN) * 3 - (k == VK_UP) * 3 + (k == VK_RIGHT) -
               (k == VK_LEFT);
          assert(++m <= 5 && p >= 0 && p < 12);
        }
        assert(p == (c == '0' ? 10 : c - '1'));
      }
    }
  }
}


#include "main.h"
#include <cstdlib>
#include <string>
#include <vector>
using namespace std;

#ifndef TEST
#include "RunnerKeys.h"
RunnerKeys keys;
bool active, playing;
int down;
ULONGLONG expiry;
size_t indexKey;
string code;
ULONGLONG nextTime;
HWND window;
bool sendKey(int k, bool up) {
  k=keys.output(k);
  INPUT i{};
  i.type = INPUT_KEYBOARD;
  i.ki.wVk = (WORD)k;
  i.ki.wScan = (WORD)MapVirtualKey(k, MAPVK_VK_TO_VSC);
  i.ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) |
                 (k >= VK_LEFT && k <= VK_DOWN ? KEYEVENTF_EXTENDEDKEY : 0);
  return SendInput(1, &i, sizeof(i)) == 1;
}
void stop() {
  if (down)
    sendKey(down, true);
  active = playing = false;
  down = 0;
  indexKey = 0;
  code.clear();
}
#include "Safe.h"
bool safe = false, waiting = false;
ULONGLONG lastSeen = 0, nextScan = 0, hidden = 0, limit = 0;
int selected = -2, prior = -2, moves = 0;
ULONGLONG backUntil = 0;
#include "Keypad.h"
int misses = 0, consistent = 0;
ULONGLONG armedUntil = 0;
void leavePad() {
  if (active || safe)
    logLine("CodeTap: keypad session closed");
  stop();
  safe = waiting = false;
  window = nullptr;
  prior = selected = -2;
  misses = moves = consistent = 0;
  armedUntil = 0;
  lastSeen = nextTime = nextScan = hidden = backUntil = expiry = limit =
      flashUntil = 0;
}
void submit(ULONGLONG now) {
  logLine("CodeTap: playback requested");
  waiting = true;
  moves = 0;
  limit = now + 18000;
  playing = true;
  nextTime = now + 300;
  return;
}
void key(DWORD k, WORD, BYTE, BOOL, BOOL alt, BOOL repeat, BOOL up) {
  if (up || repeat || alt || (k >= VK_F1 && k <= VK_F24 && k != VK_F2))
    return;
  auto now = GetTickCount64();
  if (!active && (k == keys.interact || k == VK_GAMEPAD_Y)) {
    leavePad();
    armedUntil = now + 5500;
    nextScan = now + 100;
    return;
  }
  if (k == VK_F2) {
    leavePad();
    return;
  }
  if (!active || !safe || window != GetForegroundWindow())
    return;
  if (k == VK_BACK) {
    if (playing) {
      stop();
      backUntil = 0;
      return;
    }
    if (!code.empty()) {
      code.pop_back();
      expiry = now + 150;
      flashUntil = 0;
      backUntil = now + 180;
      blockGameInput(VH_BLOCK_KEYBOARD);
    } else
      backUntil = 0;
    return;
  }
  if (selected == -2 || now - lastSeen > 300)
    return;
  if (k == VK_ESCAPE) {
    leavePad();
    return;
  }
  if (playing)
    return;
  if (k == VK_RETURN) {
    if (code.empty())
      return;
    blockGameInput(VH_BLOCK_KEYBOARD);

    submit(now);
    return;
  }
  int n = k >= '0' && k <= '9'                 ? k - '0'
          : k >= VK_NUMPAD0 && k <= VK_NUMPAD9 ? k - VK_NUMPAD0
                                               : 10;
  if (n >= 10 || (GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
      (GetAsyncKeyState(VK_SHIFT) & 0x8000) || code.size() >= 16)
    return;
  flashUntil = now + 300;
  code += char('0' + n);
  expiry = now + 150;
  blockGameInput(VH_BLOCK_KEYBOARD);
}
void run() {
  logLine("CodeTap runner preview entering");
  wchar_t path[MAX_PATH]{};
  auto hook=GetModuleHandleW(L"ViceHook.dll");
  DWORD len=hook?GetModuleFileNameW(hook,path,MAX_PATH):0;
  if(len && len<MAX_PATH){
    std::wstring ini(path);
    ini.resize(ini.find_last_of(L"\\/")+1);
    ini+=L"CodeTap.ini";
    if(GetFileAttributesW(ini.c_str())!=INVALID_FILE_ATTRIBUTES)
      logLine(keys.load(ini.c_str())?"CodeTap: runner bindings loaded":"CodeTap: invalid bindings, using defaults");
  }
  for (;;) {
    scriptWait(0);
    HWND fg = GetForegroundWindow();
    DWORD process = 0;
    GetWindowThreadProcessId(fg, &process);
    auto tick = GetTickCount64();
    if (process != GetCurrentProcessId() || (active && fg != window)) {
      leavePad();
      continue;
    }
    if (!active && !safe && tick >= armedUntil)
      continue;
    if (down) {
      if (tick < nextTime)
        continue;
      int released = down;
      if (!sendKey(released, true)) {
        stop();
        continue;
      }
      down = 0;
      prior = selected = -1;
      if (indexKey >= code.size()) {
        leavePad();
        lastSeen = 0;
        nextScan = hidden = tick + 1500;
        logLine("CodeTap: final key released, playback stopped");
        continue;
      }
      nextTime = tick + (released == VK_RETURN ? 480 : 260);
      nextScan = tick + 120;
      continue;
    }
    bool fresh = tick >= nextScan;
    if (fresh) {
      prior = selected;
      selected = scan(fg);
      nextScan = tick + (playing ? 75 : active || selected >= 0 ? 110 : 180);
      if (!safe)
        consistent =
            selected < 0 ? 0 : (prior == selected ? consistent + 1 : 1);
      if (selected != -2) {
        misses = 0;
        lastSeen = tick;
        if (consistent >= 3) {
          safe = true;
          armedUntil = 0;
        }
      } else if ((safe || active) && ++misses >= 2) {
        leavePad();
        nextScan = tick + 100;
        continue;
      }
    }
    if (selected == -2) {
      if (playing && !down && tick >= limit)
        stop();
      continue;
    }
    if (!active && safe && tick >= hidden) {
      logLine("CodeTap: keypad session opened");
      window = fg;
      active = true;
      expiry = 0;
      flashUntil = 0;
    }
    if (!active)
      continue;
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    if (window != GetForegroundWindow() || pid != GetCurrentProcessId()) {
      stop();
      continue;
    }
    auto now = GetTickCount64();

    if (!playing && !code.empty() && now < expiry + 900)
      blockGameInput(VH_BLOCK_KEYBOARD);
    if (!playing && code.size() == 4 && now >= expiry && selected >= 0 &&
        selected == prior && now - lastSeen < 200)
      submit(now);
    if (!playing && now < backUntil && (GetAsyncKeyState(VK_BACK) & 0x8000))
      blockGameInput(VH_BLOCK_KEYBOARD);
    keypad(now);
    if (!playing)
      continue;
    if (!down && now >= limit) {
      stop();
      continue;
    }
    if (waiting) {
      if (now + 15000 >= limit) {
        stop();
        continue;
      }
      if (GetAsyncKeyState(VK_RETURN) & 0x8000)
        nextTime = now + 250;
      if (now < nextTime) {
        blockGameInput(VH_BLOCK_KEYBOARD);
        continue;
      }
      waiting = false;
      nextTime = now + 120;
      prior = selected = -1;
      nextScan = now;
      continue;
    }
    if (now < nextTime)
      continue;
    if (indexKey >= code.size() || now > limit || moves > 35 || !safe) {
      stop();
      continue;
    }
    if (selected < 0 || selected != prior || now - lastSeen > 130) {
      if (now > nextTime + 2500) {
        logLine("CodeTap: tracking paused, remaining digits retained");
        code.erase(0, indexKey);
        expiry = ~0ULL - 1000;
        indexKey = 0;
        playing = false;
        waiting = false;
        flashUntil = 0;
      }
      continue;
    }
    if (!fresh)
      continue;
    int k = action(selected, code[indexKey] - '0');
    if (GetForegroundWindow() != window || !sendKey(k, false)) {
      stop();
      continue;
    }
    down = k;
    ++moves;
    if (k == VK_RETURN) {
      ++indexKey;
      logLine("CodeTap: confirm sent");
    }
    nextTime = now + keys.hold;
  }
}
BOOL WINAPI DllMain(HMODULE m, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    DisableThreadLibraryCalls(m);
    scriptRegister(m, run);
    keyboardHandlerRegister(key);
  }
  if (reason == DLL_PROCESS_DETACH) {
    stop();
    keyboardHandlerUnregister(key);
    scriptUnregister(m);
  }
  return TRUE;
}
#endif



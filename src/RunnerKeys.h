#pragma once
#include <windows.h>
#include <string>

struct RunnerKeys {
  int interact='F', left=VK_LEFT, right=VK_RIGHT, up=VK_UP, down=VK_DOWN, confirm=VK_RETURN;
  int hold=105;
  int output(int action) const {
    switch(action){
      case VK_LEFT: return left;
      case VK_RIGHT: return right;
      case VK_UP: return up;
      case VK_DOWN: return down;
      case VK_RETURN: return confirm;
      default: return action;
    }
  }
  bool load(const wchar_t* file){
    RunnerKeys next;
    int* fields[]={&next.interact,&next.left,&next.right,&next.up,&next.down,&next.confirm};
    const wchar_t* names[]={L"Interact",L"Left",L"Right",L"Up",L"Down",L"Confirm"};
    for(int i=0;i<6;i++){
      int v=GetPrivateProfileIntW(L"Keys",names[i],*fields[i],file);
      if(!((v>='A'&&v<='Z')||(v>=VK_LEFT&&v<=VK_DOWN)||v==VK_SPACE||v==VK_RETURN||v==VK_SHIFT))return false;
      for(int j=0;j<i;j++)if(*fields[j]==v)return false;
      *fields[i]=v;
    }
    next.hold=GetPrivateProfileIntW(L"Keys",L"HoldMs",105,file);
    if(next.hold<60||next.hold>200)return false;
    *this=next;
    return true;
  }
};

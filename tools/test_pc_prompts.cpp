// SPDX-License-Identifier: MIT
#include "../src/common/pc_prompt_rules.h"
#include <cstdlib>
#include <iostream>
#ifdef _WIN32
#include "../src/common/pc_prompt_memory.h"
#endif

namespace {
void Check(bool passed) {
    if (!passed) { std::cerr << "PC prompt check failed\n"; std::exit(1); }
}
}
int main() {
    using namespace pc_prompts;
    Labels labels{};
    labels[0]="Space / Enter"; labels[1]="E"; labels[2]="Mouse Left";
    labels[24]="Up"; labels[25]="Down"; labels[26]="Left"; labels[27]="Right";
    Check(Eligible(true,true,false,false,1));
    Check(!Eligible(false,true,false,false,1));
    Check(!Eligible(true,false,false,false,1));
    Check(!Eligible(true,true,true,false,1));
    Check(!Eligible(true,true,false,true,1));
    Check(!Eligible(true,true,false,false,0));
    Check(!Eligible(true,true,false,false,2));
    // Synthetic prompts exercise tokens without embedding game script.
    auto result=Format(329,"^CFFFFFFFF^<KEY_SORT> %d ^c",labels);
    Check(result && *result=="^CFFFFFFFF[Mouse Left] %d ^c");
    result=Format(1538,"^<KEY_DCD> / ^<KEY_CNL> / ^<KEY_A>",labels);
    Check(result && *result=="[E] / [Space / Enter] / [Space / Enter]");
    labels[0]="F"; labels[1]="G";
    result=Format(1538,"^<KEY_A> ^<KEY_B>",labels);
    Check(result && *result=="[F] [G]");
    result=Format(1539,"up/down directional pad; left/right directional pad",labels);
    Check(result && *result=="[Up]/[Down]; [Left]/[Right]");
    result=Format(1654,"Left/right directional pad",labels);
    Check(result && *result=="[Left]/[Right]");
    Check(!Format(329,"up/down directional pad",labels));
    Check(!Format(2546,"^<KEY_A>",labels));
    Check(!Format(0,"^<KEY_A>",labels));
    Check(!Format(329,"unchanged ^IM0b ^<KEY_UNKNOWN>",labels));
    Check(!Format(329,std::string(4097,'x'),labels));
    labels[2].clear(); Check(!Format(329,"^<KEY_SORT>",labels));
    Check(KeyLabel(0)=="Unbound" && KeyLabel(1)=="Mouse Left");
    Check(KeyLabel(13)=="Enter" && KeyLabel('Z')=="Z" && KeyLabel(0x7b)=="F12");
    Check(KeyLabel(-1).empty() && KeyLabel(256).empty());
    Check(KeyLabel(4)=="Mouse Middle" && KeyLabel(5)=="Mouse X1" && KeyLabel(6)=="Mouse X2");
    struct Binding { int key; int button; };
    // Exact key/button pairs from dev_runtime.cpp's bindings initializer.
    const std::array<Binding,19> defaults{{
        {32,0},{'E',1},{1,2},{2,3},{'Q',4},{'R',5},{16,6},{17,7},{'P',8},{9,9},
        {'W',20},{'S',21},{'A',22},{'D',23},{38,24},{40,25},{37,26},{39,27},{13,0}}};
    auto current=BindingLabels(defaults);
    Check(current[0]=="Space / Enter" && current[2]=="Mouse Left" && current[27]=="Right");
    std::vector<Binding> remapped(defaults.begin(),defaults.end());
    remapped.push_back({13,0}); // Duplicate alias is displayed once.
    remapped.push_back({0,0}); // An unbound alias does not hide actual bindings.
    remapped.push_back({0xba,20}); // Unsupported movement key must not affect sorting.
    current=BindingLabels(remapped);
    Check(current[0]=="Space / Enter" && current[20].empty());
    result=Format(329,"^<KEY_SORT>",current);
    Check(result && *result=="[Mouse Left]");
    remapped.push_back({0xba,2}); // An unsupported used action stays original.
    current=BindingLabels(remapped);
    Check(!Format(329,"^<KEY_SORT>",current));
    result=Format(1538,"^<KEY_SORT> ^<KEY_A>",current);
    Check(result && *result=="^<KEY_SORT> [Space / Enter]");
    Check(KeyLabel(27)=="Esc" && KeyLabel(0x60)=="Num 0" && KeyLabel(0x69)=="Num 9");
#ifdef _WIN32
    SYSTEM_INFO system{}; GetSystemInfo(&system);
    const size_t page=system.dwPageSize;
    auto* memory=static_cast<uint8_t*>(VirtualAlloc(nullptr,3*page,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(memory!=nullptr);
    DWORD previous=0;
    Check(VirtualProtect(memory+page,page,PAGE_NOACCESS,&previous)!=0);
    memory[page-2]='x'; memory[page-1]=0;
    auto read=ReadText(memory,uint32_t(page-2));
    Check(read && *read=="x"); // Terminator immediately before unreadable page.
    memory[page-1]='x'; Check(!ReadText(memory,uint32_t(page-2)));
    Check(VirtualProtect(memory+page,page,PAGE_READONLY,&previous)!=0);
    read=ReadText(memory,uint32_t(page-2)); Check(read && *read=="xx");
    Check(VirtualProtect(memory+page,page,PAGE_READWRITE,&previous)!=0);
    std::memset(memory+1,'x',4096); memory[4097]=0;
    read=ReadText(memory,1); Check(read && read->size()==4096);
    memory[4097]='x'; Check(!ReadText(memory,1));
    memory[4097]=0;
    Check(VirtualProtect(memory+page,page,PAGE_READWRITE|PAGE_GUARD,&previous)!=0);
    Check(!ReadText(memory,uint32_t(page)));
    Check(VirtualProtect(memory+page,page,PAGE_READWRITE,&previous)!=0);
    // Put readable host memory at the final guest bytes. The reader must accept
    // a NUL at 0xffffffff and reject crossing the guest address-space boundary.
    const auto tail=reinterpret_cast<uintptr_t>(memory+3*page-2);
    const auto* shifted=reinterpret_cast<const uint8_t*>(tail-uint64_t(0xfffffffe));
    memory[3*page-2]='z'; memory[3*page-1]=0;
    read=ReadText(shifted,0xfffffffe); Check(read && *read=="z");
    memory[3*page-1]='z'; Check(!ReadText(shifted,0xfffffffe));
    Check(!ReadText(nullptr,1) && !ReadText(memory,0));
    Check(VirtualFree(memory,0,MEM_RELEASE)!=0);
#endif
    std::cout << "PC prompt rules passed\n";
}

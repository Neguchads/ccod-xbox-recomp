#include "../src/common/stage_select_rules.h"
#include <cassert>
#include <cstdio>
using namespace dev::stage_select;
int main() {
    const auto d=Decode({13,22,3,1,0x4E,0});
    assert(d && d->stage==13 && d->room==22 && d->entry==3);
    assert(!Decode({5,22,3,1,0x4E,0})); // Boss Rush mode
    assert(!Decode({0,22,3,1,0x4E,0})); // unmapped
    assert(!Decode({13,128,3,1,0x4E,0}));
    assert(!Decode({13,22,3,1,0x59,0}));
    assert(!Decode({13,22,3,1,0x4E,1}));

    // Pack/Unpack nativo (indices 0..kNativeEntryCount-1)
    for(unsigned i=0;i<kNativeEntryCount;++i) {
        const auto r=Unpack(Pack({i,13,22,100}));
        assert(r && r->index==i && r->stage==13 && r->room==22 && r->created==100);
        assert(Fresh(*r,5100,13,22));
        assert(!Fresh(*r,5101,13,22));
        assert(!Fresh(*r,101,12,22));
        assert(!Fresh(*r,101,13,23));
    }

    // Extended destinations estao validos
    auto ext = AllDestinations();
    assert(!ext.empty());
    for (const auto& e : ext) {
        assert(AreaName(e.stage) != nullptr);
        assert(e.stage != 5); // no Boss Rush
        assert(e.room <= kMaxRoom);
        assert(e.text >= 0x4E && e.text <= 0x58);
        assert(e.extended == true);
    }

    // Pack/Unpack estendido (indices kNativeEntryCount..)
    for (unsigned i = 0; i < ext.size(); ++i) {
        const unsigned idx = kNativeEntryCount + i;
        const auto r = Unpack(Pack({idx, 13, 22, 100}));
        assert(r && r->index == idx && r->stage == 13 && r->room == 22 && r->created == 100);
    }

    // Invalidos
    assert(!Pack({kNativeEntryCount + ext.size(), 0, 0, 0}));
    assert(!Unpack(0));
    assert(!Unpack(12));
    assert(!Unpack(0x1000001));

    assert(Fresh({0,13,22,0xFFFFFFFFu},5,13,22));
    assert(SafePoll(kPollCaller,0,0,true,false,false));
    assert(!SafePoll(0,0,0,true,false,false));
    assert(!SafePoll(kPollCaller,1,0,true,false,false));
    assert(!SafePoll(kPollCaller,0,1,true,false,false));
    assert(!SafePoll(kPollCaller,0,0,false,false,false));
    assert(!SafePoll(kPollCaller,0,0,true,true,false));
    assert(!SafePoll(kPollCaller,0,0,true,false,true));

    std::puts("Stage select: native + extended destinations, request, expiry and poll guards passed");
}

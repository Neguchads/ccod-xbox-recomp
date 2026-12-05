// SPDX-License-Identifier: MIT
// Adapted from Havenkeeper, 91c26185e251568bfda05a3f4426335494fa1a67.
// See LICENSES/Havenkeeper-MIT.txt.
#include "common/cod_game_signature.h"
#include "common/dev_runtime.h"
#include "common/fairy_push_contract.h"
#include "common/guest_memory_guard.h"
#include "xdk/hle.h"
#include <array>
#include <atomic>
#include <cstring>

X86_EXTERN_FUNC(__imp__sub_0031AC20);

namespace fairy_push {
namespace {
std::atomic<bool> original_image_ready{false};

template<class T> bool Copy(const uint8_t* base,uint32_t at,T& out) noexcept {
    if(!at||!dev::ReadableGuestRange(base,at,sizeof(T)))return false;
    std::memcpy(&out,base+at,sizeof(T));return true;
}
template<size_t N> bool Signature(const uint8_t* base,uint32_t at,const cod_game_signature::Signature<N>& bytes) noexcept {
    std::array<uint8_t,N> actual{};return Copy(base,at,actual)&&bytes.Matches(actual.data());
}
uint32_t Word(const auto& bytes,size_t offset) noexcept {
    uint32_t value;std::memcpy(&value,bytes.data()+offset,4);return value;
}
constexpr uint32_t FairyModel(uint32_t subtype) noexcept {
    switch(subtype) {
    case 16:return 4122;case 27:return 9660;case 34:return 8332;
    case 35:return 8225;case 36:return 8977;case 47:return 7696;
    case 48:return 8018;case 49:return 8440;case 50:return 8444;
    case 51:return 8448;default:return 0;
    }
}
bool Contact(uint8_t* base,const X86Context& ctx) noexcept {
    ContactWitness w{};
    std::array<uint32_t,4> stack{};
    if(ctx.esp>UINT32_MAX-0x18||!Copy(base,ctx.esp,stack))return false;
    w.caller=stack[0];w.physics=ctx.edi;
    if(stack[0]!=0x32E66D||ctx.edi!=0xB4129C)return false;
    std::array<uint8_t,0x90> physics{};
    std::array<uint8_t,0x44> contact{};
    std::array<uint32_t,8> companion{};
    if(!Copy(base,ctx.edi,physics)||!Copy(base,ctx.esi,contact)||
       !Copy(base,0xB00EF0,companion)||!Copy(base,0xB41394,w.player)||
       !Copy(base,0xB23700,w.campaign_mode))return false;
    w.caller=stack[0];w.physics=ctx.edi;w.self=Word(physics,0x8C);
    w.physics_owner=w.self;w.other=Word(contact,0x38);
    w.summoned=companion[1];w.current_subtype=companion[6];
    if(!w.self||w.self!=w.player||!w.other||w.other!=w.summoned||
       !FairyDescriptor(w.current_subtype))return false;
    std::array<uint8_t,0x148> self{},other{};
    if(!Copy(base,w.self,self)||!Copy(base,w.other,other))return false;
    w.player_index=Word(self,0);w.actor_kind=Word(other,0);
    w.actor_flags=Word(self,0x130);w.other_flags=Word(other,0x130);
    std::array<uint32_t,12> self_collision{},other_collision{};
    if(!Copy(base,Word(self,0x120),self_collision)||
       !Copy(base,Word(other,0x120),other_collision))return false;
    // Original 35CA10 iterates four current collider slots. The live Leaffle
    // witness used a non-slot0 body. Select only source contact shapes whose
    // membership is proven by those already-read current collider arrays.
    for(size_t i=0;i<4;++i){w.self_shapes[i]=self_collision[i];w.other_shapes[i]=other_collision[i];}
    w.callback=self_collision[4];w.contact_self_shape=Word(contact,0x34);
    w.contact_other_shape=Word(contact,0x30);w.contact_type=Word(contact,0x3C);
    w.self_shape=w.contact_self_shape;w.other_shape=w.contact_other_shape;
    std::array<uint8_t,0x40> self_shape{},other_shape{};
    if(!CurrentShapeMember(w.self_shape,w.self_shapes)||!CurrentShapeMember(w.other_shape,w.other_shapes)||
       !Copy(base,w.self_shape,self_shape)||
       !Copy(base,w.other_shape,other_shape))return false;
    w.self_shape_type=Word(self_shape,0x0C);w.other_shape_type=Word(other_shape,0x0C);
    uint32_t owner=0;
    const auto self_data=Word(self_shape,0x18),other_data=Word(other_shape,0x18);
    if(!self_data||!other_data||self_data>UINT32_MAX-0x10||other_data>UINT32_MAX-0x10)return false;
    if(!Copy(base,self_data+0x10,owner))return false;
    w.self_shape_owner=owner;
    if(!Copy(base,other_data+0x10,owner))return false;
    w.other_shape_owner=owner;
    w.output=ctx.esp+0x18;w.argument_output=stack[1];
    w.argument_self=stack[2];w.argument_other=stack[3];

    // Re-read the original live category3 resource directory and its selected
    // C010 descriptor. A stale capture, filename, or category3 alone is insufficient.
    uint32_t table=0;
    std::array<uint8_t,0x110> directory{};
    if(!Copy(base,0xAF75F0,table)||!table||!Copy(base,table,directory)||
       Word(directory,0)!=0xE000)return false;
    uint16_t maximum=0;std::memcpy(&maximum,directory.data()+0x0A,2);
    if(w.current_subtype>maximum||w.current_subtype>=256)return false;
    const auto slot=directory[0x10+w.current_subtype];
    const uint64_t entry=uint64_t(table)+0x110+uint64_t(slot)*96;
    std::array<uint32_t,24> record{};
    if(entry>UINT32_MAX||!Copy(base,uint32_t(entry),record))return false;
    w.table_kind=record[9]&0x7FFFFFFF;w.table_subtype=record[0];w.table_descriptor=record[10];
    std::array<uint32_t,16> descriptor{};
    std::array<uint8_t,12> object{};
    if(!(record[9]&0x80000000)||!record[11]||!Copy(base,record[11],descriptor)||
       other[0x100]!=1||!Copy(base,Word(other,0x104),object))return false;
    const auto model=Word(object,4),instance=Word(object,8);
    std::array<uint32_t,2> model_header{};
    w.descriptor_model_matches=model&&instance&&Copy(base,model,model_header)&&
        model_header[0]==0xFFFF0003&&model_header[1]==8&&
        descriptor[0]==0xC010&&(descriptor[1]&0x80000000)&&descriptor[2]>0&&descriptor[2]<=64&&
        descriptor[4]==model&&descriptor[12]==1&&descriptor[13]==0x80000003&&
        descriptor[14]==FairyModel(w.current_subtype)&&descriptor[15]==model;
    return SuppressContact(true, true, w);
}
}
}

void dev::ValidateFairyPushImage(uint8_t* base) {
    using fairy_push::Signature;
    fairy_push::original_image_ready.store(
        Signature(base,0x31AC20,cod_game_signature::Signature<16>{"c77eda39c65fe5a4ec3b84f60463bc231d998d228e5e28629409e6d1dc2944cb"})&&
        Signature(base,0x32E668,cod_game_signature::Signature<16>{"0edef4f9e38f2f779730b6008006f21029bdfdffdd38fcddf2a54fec4097502b"})&&
        Signature(base,0x334950,cod_game_signature::Signature<16>{"34b0559d02b50606e6443e92ddd0fda03e7e2970315302f7c08b046a047467b2"})&&
        Signature(base,0x143FD0,cod_game_signature::Signature<6>{"08b760230eb7a04949d9ccbe75640817166161e6b9f5540fcbe122eda9cc8692"})&&
        Signature(base,0x2F7180,cod_game_signature::Signature<6>{"bc3907a7642efffca3084e5cea494081e0663c6bd0a18341bb41c54e581b38f8"})&&
        Signature(base,0x144526,cod_game_signature::Signature<21>{"efce53e9d016bebf544a377c045876bb6fc0b28ff43d53824e8f03b3c74144ae"})&&
        Signature(base,0x14463D,cod_game_signature::Signature<8>{"beb855d8972a66033bd0abbfee59d530f64a70737975a4a49fab9495f5c94156"})&&
        Signature(base,0x33387F,cod_game_signature::Signature<6>{"e5fbc625be8ea68a133824c0aa9a1d6b6329a6187a42d389a9c194c7347490d8"})&&
        Signature(base,0x32E570,cod_game_signature::Signature<7>{"b82e32afc3ce0baa68bca492c449f14cc95912af5773fdaff81a323021b12cf9"})&&
        Signature(base,0x35CB01,cod_game_signature::Signature<13>{"7da8516ca5e71e7859730df0ba1640b98c3e36903de570423ae230ea8628b360"}));
}

X86_FUNC(sub_0031AC20) {
    if (dev::fairy_no_push_hector.load(std::memory_order_relaxed) &&
        fairy_push::original_image_ready.load(std::memory_order_relaxed) &&
        fairy_push::Contact(base, ctx)) {
        // Return the original caller's no-intersection result.
        ctx.eax = 0;
        ctx.esp += 4;
        return;
    }
    __imp__sub_0031AC20(ctx, base);
}

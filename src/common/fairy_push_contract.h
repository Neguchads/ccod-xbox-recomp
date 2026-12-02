// SPDX-License-Identifier: MIT
// Adapted from Havenkeeper, 91c26185e251568bfda05a3f4426335494fa1a67.
// See LICENSES/Havenkeeper-MIT.txt.
#pragma once
#include <cstdint>
#include <array>

namespace fairy_push {
// game.dar resource105 (category3) -> actual C010 resources contained in the
// ten original fmlrfairy archives. These are not a range of all companions.
constexpr uint32_t FairyDescriptor(uint32_t subtype) noexcept {
    switch(subtype) {
    case 16:return 8366; case 27:return 11793;
    case 34:return 13726; case 35:return 13728; case 36:return 13730;
    case 47:return 13865; case 48:return 13867; case 49:return 13869;
    case 50:return 13871; case 51:return 13873;
    default:return 0;
    }
}
constexpr bool CurrentShapeMember(uint32_t shape,const std::array<uint32_t,4>& slots) noexcept {
    if(!shape)return false;
    for(uint32_t slot:slots)if(slot==shape)return true;
    return false;
}
struct ContactWitness {
    uint32_t caller{}, physics{}, self{}, player{}, other{}, summoned{};
    uint32_t player_index{}, physics_owner{}, current_subtype{}, actor_kind{};
    uint32_t self_shape{}, other_shape{}, contact_self_shape{}, contact_other_shape{};
    std::array<uint32_t,4> self_shapes{},other_shapes{};
    uint32_t self_shape_owner{}, other_shape_owner{}, callback{};
    uint32_t output{}, argument_output{}, argument_self{}, argument_other{};
    uint32_t self_shape_type{}, other_shape_type{}, contact_type{};
    uint32_t table_kind{}, table_subtype{}, table_descriptor{};
    bool descriptor_model_matches{};
    uint32_t actor_flags{}, other_flags{};
    uint32_t campaign_mode{};
};
constexpr bool SuppressContact(bool enabled, bool original_image,
                               const ContactWitness& w) noexcept {
    const uint32_t descriptor=FairyDescriptor(w.current_subtype);
    return enabled && original_image && descriptor &&
        w.caller==0x32E66D && w.physics==0xB4129C &&
        w.self && w.self==w.player && w.player_index==0 && w.campaign_mode==0 &&
        w.physics_owner==w.self && w.other && w.other!=w.self &&
        w.other==w.summoned && w.actor_kind==(3u|(w.current_subtype<<16)) &&
        !(w.actor_flags&0x104) && !(w.other_flags&0x104) &&
        w.self_shape && w.other_shape && w.self_shape!=w.other_shape &&
        CurrentShapeMember(w.self_shape,w.self_shapes) && CurrentShapeMember(w.other_shape,w.other_shapes) &&
        w.contact_self_shape==w.self_shape && w.contact_other_shape==w.other_shape &&
        w.self_shape_owner==w.self && w.other_shape_owner==w.other &&
        w.callback==0x334950 && w.self_shape_type==2 && w.other_shape_type==2 &&
        w.contact_type!=10 && w.argument_output==w.output &&
        w.argument_self==w.self_shape+0x20 && w.argument_other==w.other_shape+0x20 &&
        w.table_kind==3 && w.table_subtype==w.current_subtype &&
        w.table_descriptor==descriptor && w.descriptor_model_matches;
}
}

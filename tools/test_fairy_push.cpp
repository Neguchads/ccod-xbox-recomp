#include "../src/common/fairy_push_contract.h"

namespace {
constexpr fairy_push::ContactWitness FairyContact() {
    fairy_push::ContactWitness w{};
    w.caller = 0x32E66D;
    w.physics = 0xB4129C;
    w.self = w.player = w.physics_owner = 1;
    w.other = w.summoned = 2;
    w.current_subtype = w.table_subtype = 16;
    w.actor_kind = 3 | (16u << 16);
    w.self_shape = w.contact_self_shape = 0x1000;
    w.other_shape = w.contact_other_shape = 0x2000;
    w.self_shapes[1] = w.self_shape;
    w.other_shapes[2] = w.other_shape;
    w.self_shape_owner = w.self;
    w.other_shape_owner = w.other;
    w.callback = 0x334950;
    w.output = w.argument_output = 0x3000;
    w.argument_self = w.self_shape + 0x20;
    w.argument_other = w.other_shape + 0x20;
    w.self_shape_type = w.other_shape_type = 2;
    w.table_kind = 3;
    w.table_descriptor = fairy_push::FairyDescriptor(w.current_subtype);
    w.descriptor_model_matches = true;
    return w;
}

constexpr bool RejectsUnqualifiedContacts() {
    using fairy_push::SuppressContact;
    auto w = FairyContact();
    if (!SuppressContact(true, true, w) || SuppressContact(false, true, w) ||
        SuppressContact(true, false, w)) return false;
    w.current_subtype = 0;
    if (SuppressContact(true, true, w)) return false;
    w = FairyContact();
    w.campaign_mode = 1;
    if (SuppressContact(true, true, w)) return false;
    w = FairyContact();
    w.other_shape_owner = 3;
    if (SuppressContact(true, true, w)) return false;
    w = FairyContact();
    w.summoned = 3;
    if (SuppressContact(true, true, w)) return false;
    w = FairyContact();
    w.descriptor_model_matches = false;
    return !SuppressContact(true, true, w);
}

static_assert(RejectsUnqualifiedContacts());
}

int main() {}

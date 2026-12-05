#include "../src/common/view_distance_rules.h"

using namespace cod_view;

static_assert(DistancePreset(150, kDrawDistances) == 150);
static_assert(DistancePreset(0, kDrawDistances) == 100);
static_assert(DistancePreset(0, kFogDistances) == 0);
static_assert(DistancePreset(-1, kFogDistances) == 100);
static_assert(DrawFar(19600, 100) == 19600);
static_assert(DrawFar(19600, 150) == 29400);
static_assert(DrawFar(19600, 400) == 78400);
static_assert(DrawFar(1073741824, 400) == 1073741823);
static_assert(DrawFar(-1, 400) == -1);
static_assert(ProjectionDistance(640, 100) == 640);
static_assert(ProjectionDistance(640, 150) == 427);
static_assert(ProjectionDistance(640, 200) == 320);
static_assert(ProjectionDistance(640, 500) == 320);
static_assert(ProjectionDistance(1, 200) == 1);
static_assert(ProjectionDistance(-1, 200) == -1);

constexpr FogCoefficients original{-128.0f, 2560000.0f};
static_assert(FogAtDistance(original, 100).a == original.a);
static_assert(FogAtDistance(original, 100).b == original.b);
static_assert(FogAtDistance(original, 150).a == original.a);
static_assert(FogAtDistance(original, 150).b == 3840000.0f);
static_assert(FogAtDistance(original, 400).b == 10240000.0f);
static_assert(FogAtDistance(original, 0).b / 1000000.0f + FogAtDistance(original, 0).a >= 128.0f);

int main() {}

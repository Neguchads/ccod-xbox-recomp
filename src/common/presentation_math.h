#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace cod_view {
inline uint32_t ResolveTaps(float source_w, float source_h, float output_w, float output_h) {
    if (output_w <= 0 || output_h <= 0) return 1;
    const float ratio = std::max(source_w / output_w, source_h / output_h);
    return uint32_t(std::ceil(std::clamp(ratio - .01f, 1.0f, 4.0f)));
}
inline constexpr int kPresentationSpatialAaMode = 1, kPresentationSupersamplingMode = 2;
inline constexpr int kSceneSmoothingMode = 3, kSceneSharpeningMode = 3;
struct ScenePassPlan {
    bool track_boundary = false;
    bool spatial_aa = false;
    float sharpening = 0;
    bool sharpen_after_smoothing = false;
};
inline ScenePassPlan PlanScenePass(int antialias, int shader, float sharpness_percent, bool capture) {
    const float strength = std::isfinite(sharpness_percent)
        ? std::clamp(sharpness_percent, 0.0f, 100.0f) : 0.0f;
    const float sharpening = shader == kSceneSharpeningMode ? strength * .02f : 0.0f;
    return {capture || antialias == kSceneSmoothingMode || shader == kSceneSharpeningMode,
            antialias == kSceneSmoothingMode,
            sharpening,
            antialias == kSceneSmoothingMode && sharpening > 0};
}
struct PresentationBlitPlan {
    float uv_width = 1, uv_height = 1;
    uint32_t taps = 1;
    bool spatial_aa = false;
};
inline PresentationBlitPlan PlanPresentation(int antialias, float source_w, float source_h,
                                               float output_w, float output_h) {
    PresentationBlitPlan plan;
    if (antialias == kPresentationSpatialAaMode) plan.spatial_aa = true;
    if (antialias == kPresentationSupersamplingMode)
        plan.taps = ResolveTaps(source_w, source_h, output_w, output_h);
    return plan;
}
// Proporcao da tela: 0 automatica (a da janela), 1 4:3, 2 16:9, 3 16:10.
// O console so informa 4:3 ou 16:9 ao jogo. Quando a proporcao pedida difere da que o jogo recebeu
// ao criar o dispositivo, o eixo x da projecao e corrigido para a imagem nao esticar.
inline constexpr int kAspectAuto = 0, kAspect4x3 = 1, kAspect16x9 = 2, kAspect16x10 = 3;
inline bool AspectWidescreen(int mode, bool auto_wide) {
    if (mode == kAspect4x3) return false;
    if (mode == kAspect16x9 || mode == kAspect16x10) return true;
    return auto_wide;
}
inline float AspectWidthOverHeight(int mode, bool auto_wide) {
    if (mode == kAspect4x3) return 4.0f / 3.0f;
    if (mode == kAspect16x9) return 16.0f / 9.0f;
    if (mode == kAspect16x10) return 16.0f / 10.0f;
    return auto_wide ? 16.0f / 9.0f : 4.0f / 3.0f;
}
// Fator do eixo x da projecao: a proporcao recebida pelo jogo dividida pela proporcao pedida.
inline float AspectProjectionScale(int mode, bool auto_wide, float boot_aspect) {
    const float wanted = AspectWidthOverHeight(mode, auto_wide);
    if (!std::isfinite(boot_aspect) || !std::isfinite(wanted) || boot_aspect <= 0 || wanted <= 0) return 1;
    return boot_aspect / wanted;
}
inline float HudCoordinate(float value,float scale,bool horizontal) {
    const float anchor=horizontal ? -256.0f : (value>0 ? 224.0f : -224.0f);
    return anchor+(value-anchor)*scale;
}
// Painel do inimigo (sub_00309010): nome e barra terminam em x=216 (0xD8), "Lv" em 240.
// O ponto 216 vai para o centro da tela; a altura segue a ancora inferior do HUD.
// Minimapa: posicao relativa 0..1 dentro da area livre da tela (1,0 = canto superior direito, o padrao);
// a caixa nunca sai da tela, mesmo se a tela for menor que ela.
struct Point2 { float x=0,y=0; };
inline Point2 MinimapOrigin(Point2 display,Point2 size,float margin,float fx,float fy) {
    auto axis=[&](float screen,float box,float f){
        const float t=std::isfinite(f) ? std::clamp(f,0.0f,1.0f) : 0.0f;
        return margin+t*std::max(0.0f,screen-box-2*margin);
    };
    return {axis(display.x,size.x,std::isfinite(fx) ? fx : 1.0f),axis(display.y,size.y,fy)};
}
inline float EnemyPanelCoordinate(float value,float scale) {
    return (value-216.0f)*scale;
}
inline int32_t Focal(int32_t value,float field_scale) {
    if(value<=0 || !std::isfinite(field_scale) || field_scale<=0) return value;
    return int32_t(std::clamp(std::round(value/field_scale),64.0f,8192.0f));
}
struct Vec3 { float x=0,y=0,z=0; };
inline Vec3 Direction(float yaw,float pitch) {
    return {std::sin(yaw)*std::cos(pitch),std::sin(pitch),std::cos(yaw)*std::cos(pitch)};
}
inline Vec3 OrbitTarget(Vec3 player,float height) {
    return {player.x,player.y-120-height,player.z};
}
inline Vec3 OrbitPosition(Vec3 target,float yaw,float pitch,float distance) {
    const auto forward=Direction(yaw,pitch);
    return {target.x-forward.x*distance,target.y-forward.y*distance,target.z-forward.z*distance};
}
inline float FollowYaw(float current,float wanted,float factor) {
    return current+std::remainder(wanted-current,6.28318530718f)*std::clamp(factor,0.f,1.f);
}
// Ajuste do usuario (graus) sobre os angulos nativos da view, em radianos: sub_00361FE0 grava
// view+0x20 = (inclinacao, -angulo, 0); sub_00362190 gira a matriz em Z por view+0x15C (sub_00386900).
inline constexpr float kMaxCameraYaw=180,kMaxCameraPitch=60,kMaxCameraRoll=45;
struct ViewAngles { Vec3 angles; float roll=0; };
inline ViewAngles AdjustViewAngles(Vec3 angles,float roll,float yaw_degrees,float pitch_degrees,float roll_degrees) {
    constexpr float radians=3.14159265358979f/180;
    auto limit=[](float value,float maximum){return std::isfinite(value) ? std::clamp(value,-maximum,maximum) : 0.0f;};
    return {{angles.x+limit(pitch_degrees,kMaxCameraPitch)*radians,angles.y-limit(yaw_degrees,kMaxCameraYaw)*radians,angles.z},
            roll+limit(roll_degrees,kMaxCameraRoll)*radians};
}
}

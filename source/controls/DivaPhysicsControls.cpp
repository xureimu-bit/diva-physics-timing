#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <string>
#include <imgui.h>
#include <reshade.hpp>
#include "../physics_settings.hpp"
extern "C" __declspec(dllexport) const char* NAME="Diva Physics Controls";
extern "C" __declspec(dllexport) const char* DESCRIPTION="Independent hair and skirt/clothing physics controls for Diva Physics Timing 0.1.18.";
static bool registered=false;
static physics_settings::GetControls getControls=nullptr;
static physics_settings::PatchControls patchControls=nullptr;
static bool submitted=false,submitFailed=false;
static uint32_t edited=0;
static physics_settings::Controls draft;
static void resolve() {
    if(getControls)return;
    HMODULE core=GetModuleHandleW(L"DivaPhysicsTiming.dll");if(!core)return;
    wchar_t corePath[32768]{},exePath[32768]{};
    if(!GetModuleFileNameW(core,corePath,32768)||!GetModuleFileNameW(nullptr,exePath,32768))return;
    std::wstring expected(exePath);expected.resize(expected.find_last_of(L"\\/")+1);expected+=L"mods\\Diva Physics Timing\\DivaPhysicsTiming.dll";
    if(_wcsicmp(expected.c_str(),corePath))return;
    getControls=reinterpret_cast<physics_settings::GetControls>(GetProcAddress(core,"DivaPhysicsGetControls"));
    patchControls=reinterpret_cast<physics_settings::PatchControls>(GetProcAddress(core,"DivaPhysicsPatchControls"));
}
static bool checkbox(const char* label,int32_t& value) {bool b=value!=0;if(ImGui::Checkbox(label,&b)){value=b?1:0;return true;}return false;}
static void submit() {
    submitted=patchControls(&draft,edited);
    submitFailed=!submitted;
}
static void draw(reshade::api::effect_runtime*) {
    using namespace physics_settings;
    resolve();Controls active;
    if(!getControls||!getControls(&active)||!active.armed) {
        ImGui::TextWrapped("尚未连接物理模组。请在 DMM 启用 Diva Physics Timing 0.1.18，然后重启游戏。");return;
    }
    if(!patchControls) {
        ImGui::TextWrapped("当前物理模组不支持按项保存。请同时更新 DivaPhysicsTiming.dll 和面板插件。");return;
    }
    if(submitted&&!active.pending) {
        submitted=false;
        if(!active.lastSaveError)edited=0; // Keep failed edits available for retry.
    }
    refreshDraft(draft,active,edited);
    ImGui::Text("当前：%s | 头发 %d Hz | 裙子/服装 %d Hz",active.mode?"开启":"关闭",active.hairHz,active.clothingHz);
    if(active.pending)ImGui::TextUnformatted("正在应用……");
    if(active.lastSaveError)ImGui::Text("保存失败（Windows 错误 %d）；请重试。",active.lastSaveError);
    if(submitFailed)ImGui::TextUnformatted("本次修改未被接受，请重新读取当前设置。");
    ImGui::Separator();
    ImGui::BeginDisabled(active.pending!=0);
    if(checkbox("启用物理修复",draft.mode))edited|=ModeField;
    ImGui::TextUnformatted("头发");
    if(checkbox("修复头发物理",draft.hairEnabled))edited|=HairEnabledField;
    if(ImGui::SliderInt("头发频率 (Hz)",&draft.hairHz,minHz,maxHz,"%d",ImGuiSliderFlags_AlwaysClamp))edited|=HairHzField;
    if(checkbox("头发显示插值",draft.hairInterpolation))edited|=HairInterpolationField;
    if(checkbox("额外头发平滑",draft.hairSmoothing))edited|=HairSmoothingField;
    ImGui::TextWrapped("额外平滑需开启显示插值；会增加约半个物理周期的发束显示延迟。");
    ImGui::Separator();ImGui::TextUnformatted("裙子 / 服装");
    if(checkbox("修复裙子/服装物理",draft.clothingEnabled))edited|=ClothingEnabledField;
    if(ImGui::SliderInt("裙子/服装频率 (Hz)",&draft.clothingHz,minHz,maxHz,"%d",ImGuiSliderFlags_AlwaysClamp))edited|=ClothingHzField;
    if(checkbox("裙子/服装显示插值",draft.clothingInterpolation))edited|=ClothingInterpolationField;
    ImGui::TextWrapped("旧配置未指定 ClothingInterpolation 时，此项显示布料状态，骨骼裙子沿用 InterpolateOsage。");
    ImGui::TextWrapped("频率调高可能减小摆动幅度。可先试头发 40 Hz、裙子 30 Hz；其他身体物理沿用原设置。");
    ImGui::Separator();
    ImGui::BeginDisabled(!edited);
    if(ImGui::Button("应用并保存"))submit();
    ImGui::EndDisabled();
    ImGui::SameLine();
    if(ImGui::Button("恢复 30 Hz 默认")){draft={};edited=AllFields;submit();}
    ImGui::SameLine();if(ImGui::Button("读取当前设置")){draft=active;edited=0;submitFailed=false;}
    ImGui::EndDisabled();
    if(edited&&!submitted)ImGui::TextUnformatted("有修改尚未应用。");
    ImGui::TextWrapped("点击应用后立即生效，无需重启。关闭某组修复会恢复该组的游戏原生物理；不会冻结头发或裙子。");
}
BOOL WINAPI DllMain(HINSTANCE instance,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH){DisableThreadLibraryCalls(instance);registered=reshade::register_addon(instance);if(!registered){reshade::unregister_addon(instance);return FALSE;}reshade::register_overlay(nullptr,draw);}
    if(reason==DLL_PROCESS_DETACH&&registered){reshade::unregister_overlay(nullptr,draw);reshade::unregister_addon(instance);}
    return TRUE;
}

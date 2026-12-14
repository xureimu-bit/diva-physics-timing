#pragma once
#include <cstdint>
#include <cstring>
#include <initializer_list>
namespace physics_settings {
enum class Group { Other, Hair, Clothing };
inline Group namedGroup(const char* name) {
    if(!name)return Group::Other;
    for(auto prefix:{"c_hair_","c_fhair_","c_mhair_","c_tail_"})
        if(!std::strncmp(name,prefix,std::strlen(prefix)))return Group::Hair;
    for(auto prefix:{"c_skirt_","c_level_","c_jacket_","c_sleeve_","c_belt","c_necktie_","c_hood_","c_tag_","c_boots_","c_dress_","c_ribbon_"})
        if(!std::strncmp(name,prefix,std::strlen(prefix)))return Group::Clothing;
    return Group::Other;
}
constexpr int minHz=20,maxHz=60;
inline int validOverride(int value){return value>=minHz&&value<=maxHz?value:0;}
struct Controls {
    uint32_t size=sizeof(Controls),version=1;
    int32_t mode=1,hairHz=30,clothingHz=30,hairEnabled=1,clothingEnabled=1;
    int32_t hairInterpolation=1,hairSmoothing=0,clothingInterpolation=1;
    int32_t armed=0,pending=0,lastSaveError=0;
    uint32_t revision=0;
};
static_assert(sizeof(Controls)==56,"stable controls ABI");
inline bool valid(const Controls& s){
    auto flag=[](int n){return n==0||n==1;};
    return s.size==sizeof(Controls)&&s.version==1&&validOverride(s.hairHz)==s.hairHz
        &&validOverride(s.clothingHz)==s.clothingHz&&s.hairHz!=0&&s.clothingHz!=0
        &&flag(s.mode)&&flag(s.hairEnabled)&&flag(s.clothingEnabled)
        &&flag(s.hairInterpolation)&&flag(s.hairSmoothing)&&flag(s.clothingInterpolation);
}
// Keep the v1 full-snapshot ABI. The panel uses a separate, masked write so
// unedited keys (including absent legacy overrides) survive external reloads.
enum ControlFields : uint32_t {
    ModeField=1u<<0, HairHzField=1u<<1, ClothingHzField=1u<<2,
    HairEnabledField=1u<<3, ClothingEnabledField=1u<<4,
    HairInterpolationField=1u<<5, HairSmoothingField=1u<<6, ClothingInterpolationField=1u<<7,
    AllFields=(1u<<8)-1
};
struct ControlField {uint32_t bit;const wchar_t* key;int32_t Controls::*member;};
inline constexpr ControlField controlFields[]={
    {ModeField,L"Mode",&Controls::mode},
    {HairHzField,L"HairHz",&Controls::hairHz},
    {ClothingHzField,L"ClothingHz",&Controls::clothingHz},
    {HairEnabledField,L"HairEnabled",&Controls::hairEnabled},
    {ClothingEnabledField,L"ClothingEnabled",&Controls::clothingEnabled},
    {HairInterpolationField,L"HairInterpolation",&Controls::hairInterpolation},
    {HairSmoothingField,L"HairSmoothing",&Controls::hairSmoothing},
    {ClothingInterpolationField,L"ClothingInterpolation",&Controls::clothingInterpolation}
};
inline void refreshDraft(Controls& draft,const Controls& active,uint32_t edited) {
    for(const auto& field:controlFields)
        if(!(edited&field.bit))draft.*field.member=active.*field.member;
}
using PatchControls=bool(__cdecl*)(const Controls*,uint32_t);
using GetControls=bool(__cdecl*)(Controls*);
using SetControls=bool(__cdecl*)(const Controls*);
}

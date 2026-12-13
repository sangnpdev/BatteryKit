#pragma once
#include <span>
#include <optional>
#include <array>
namespace bk {
struct VxeBattery { int percent; bool charging; };
inline std::array<unsigned char,17> vxeCommand(){std::array<unsigned char,17> r{};r[0]=8;r[1]=4;r[16]=0x49;return r;}
inline std::optional<VxeBattery> parseVxe(std::span<const unsigned char> r){if(r.size()<10||r[0]!=8||r[1]!=4||r[6]>100||r[7]>1||(r[8]==0&&r[9]==0))return {};return VxeBattery{r[6],r[7]==1};}
}

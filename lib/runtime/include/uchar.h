#pragma once
extern "C++" {
#include <cuchar>
using std::c16rtomb;
using std::c32rtomb;
using std::c8rtomb;
using std::mbrtoc16;
using std::mbrtoc32;
using std::mbrtoc8;
using std::mbstate_t;
using std::size_t;
}

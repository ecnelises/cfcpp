#pragma once
#include <cstdlib>
#if defined(__linux__) && (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) || \
                           (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200809L))
extern "C" char *mkdtemp(char *);
#endif
using std::size_t;
using std::div_t;
using std::ldiv_t;
using std::lldiv_t;
using std::getenv;
using std::rand;
using std::srand;
using std::system;
using std::qsort;
using std::abs;
using std::labs;
using std::llabs;
using std::div;
using std::ldiv;
using std::lldiv;
using std::mblen;
using std::mbtowc;
using std::wctomb;
using std::mbstowcs;
using std::wcstombs;

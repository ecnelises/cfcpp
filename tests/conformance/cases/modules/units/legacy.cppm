module;
#include "legacy.hpp"
export module legacy_api;
export template <class T> int value(T n) { return legacy(n); }

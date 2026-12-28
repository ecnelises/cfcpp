export module semantic_template_application;

export namespace provider {
template<class T> struct Slot { T value; };
template<class T> using Ptr = T*;
}
export template<template<class> class F, class T> struct Holder { F<T> data; };
export template<template<class> class F, class T> using Select = F<T>;
export template<class T> using Stored = Holder<provider::Slot, T>;
export template<class T> using Address = Select<provider::Ptr, T>;
export template<class T, template<class> class View>
using Wrapped = Holder<View, T>;
export template<class T, template<class> class View>
using Forward = Select<View, T>;

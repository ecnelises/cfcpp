export module semantic_template_size;
export template<template<class> class C, class T>
concept Good = (sizeof(C<T>) > 0);
export namespace lib {
template<class V> struct Box {};
template<class T, template<class> class U = Box> concept Via = Good<U, T>;
}
export template<class T> requires lib::Via<T>
constexpr int select(T) { return 1; }
export template<class T> requires (Good<lib::Box, T> && sizeof(T) > 0)
constexpr int select(T) { return 42; }

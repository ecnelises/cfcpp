export module semantic_enclosing_bad_forward_pack;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<class T, template<class> concept... Cs>
concept Group = (Cs<T> && ...);
export template<template<class> concept... P> struct X {
  template<class T>
    requires A<T>
  static int f(T v) {
    return 1;
  }
  template<class T>
    requires(A<T> && Group<T, P...>)
  static int f(T v) {
    return 42;
  }
};

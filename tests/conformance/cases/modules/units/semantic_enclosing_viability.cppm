export module semantic_enclosing_viability;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<class T>
concept Never = sizeof(T) == 0;
export template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
    requires P<T>
  static int f(T v) {
    return 1;
  }
  template<class T>
    requires Q<T>
  static int f(T v) {
    return 42;
  }
};

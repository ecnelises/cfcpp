export module semantic_enclosing_bad_hiding_pair;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<class T>
concept P = A<T>;
export template<class T>
concept Q = P<T> && true;
export template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires P<T>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires Q<T>
  {
    return 42;
  }
};

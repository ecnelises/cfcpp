export module semantic_enclosing_bad_class_default;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<class T, template<class> concept C>
concept Via = C<T>;
export template<template<class> concept P = A, template<class> concept Q = B>
struct X {
  template<class T>
  static int f(T v)
    requires Via<T, P>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires Via<T, Q>
  {
    return 42;
  }
};

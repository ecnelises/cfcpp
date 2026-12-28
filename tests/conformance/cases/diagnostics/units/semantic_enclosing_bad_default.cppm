export module semantic_enclosing_bad_default;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<class T, template<class> concept C,
                template<class> concept F = C>
concept Def = F<T>;
export template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires Def<T, P>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires Def<T, Q>
  {
    return 42;
  }
};

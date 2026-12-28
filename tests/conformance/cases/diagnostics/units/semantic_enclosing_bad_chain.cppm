export module semantic_enclosing_bad_chain;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<class T, template<class> concept C>
concept Via = C<T>;
export template<class T, template<class> concept C>
concept Pair = Via<T, C> && A<T>;
export template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires Pair<T, P>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires Pair<T, Q>
  {
    return 42;
  }
};

export module semantic_enclosing_bad_member;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  int f(T v) const
    requires A<T>
  {
    return 1;
  }
  template<class T>
  int f(T v) const
    requires(A<T> && Q<T>)
  {
    return 42;
  }
};

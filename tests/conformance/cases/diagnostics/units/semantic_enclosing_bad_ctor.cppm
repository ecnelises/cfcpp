export module semantic_enclosing_bad_ctor;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<template<class> concept P, template<class> concept Q> struct X {
  int result;
  X(int v)
    requires A<int>
  {
    result = 1;
  }
  X(int v)
    requires(A<int> && Q<int>)
  {
    result = 42;
  }
};

export module semantic_enclosing_bad_conversion;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<template<class> concept P, template<class> concept Q> struct X {
  operator int() const
    requires A<int>
  {
    return 1;
  }
  operator int() const
    requires(A<int> && Q<int>)
  {
    return 42;
  }
};

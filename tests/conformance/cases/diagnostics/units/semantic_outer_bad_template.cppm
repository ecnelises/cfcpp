export module semantic_outer_bad_template;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct R {};
export template<template<class> class P> struct X {
  template<class V>
  int f(V v) const
    requires A<P<int>>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<R<int>> && true)
  {
    return 42;
  }
};

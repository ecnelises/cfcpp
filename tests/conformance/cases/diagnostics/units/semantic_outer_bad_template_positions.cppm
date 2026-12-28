export module semantic_outer_bad_template_positions;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T> struct R {};
export template<template<class> class P, template<class> class Q> struct X {
  template<class V>
  int f(V v) const
    requires A<P<int>>
  {
    return 1;
  }
  template<class V>
  int f(V v) const
    requires(A<Q<int>> && true)
  {
    return 42;
  }
};

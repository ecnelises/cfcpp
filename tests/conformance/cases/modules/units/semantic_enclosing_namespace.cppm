export module semantic_enclosing_namespace;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export namespace ns {
template<class T>
concept P = A<T>;
template<class T>
concept Q = P<T> && true;
} // namespace ns
export template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires ns::P<T>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires ns::Q<T>
  {
    return 42;
  }
};

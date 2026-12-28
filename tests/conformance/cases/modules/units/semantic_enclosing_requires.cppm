export module semantic_enclosing_requires;
export template<class T>
concept A = sizeof(T) > 0;
export template<class T>
concept B = A<T> && sizeof(T) < 9;
export template<class T, template<class> concept C>
concept Test = requires { requires C<T>; };
export template<template<class> concept P, template<class> concept Q> struct X {
  template<class T>
  static int f(T v)
    requires Test<T, P>
  {
    return 1;
  }
  template<class T>
  static int f(T v)
    requires(Test<T, P> && true)
  {
    return 42;
  }
};

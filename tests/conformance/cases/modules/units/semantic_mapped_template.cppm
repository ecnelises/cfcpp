export module semantic_mapped_template;
export template<class U> struct Wrap {
  U v;
};
export template<int N>
concept Positive = N > 0;
export template<template<class> class C, class T>
concept Via = Positive<sizeof(C<T>)>;
export template<class T>
  requires Positive<4>
int choose(T value_arg) {
  return 1;
}
export template<class T>
  requires(Via<Wrap, int> && true)
int choose(T value_arg) {
  return 42;
}

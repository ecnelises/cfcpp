export module semantic_nested_args_bad_valuehead;
export template<int... I> struct Seq {};
export template<template<int...> class C, int... N> int f(C<N...>) {
  return (N + ... + 0);
}

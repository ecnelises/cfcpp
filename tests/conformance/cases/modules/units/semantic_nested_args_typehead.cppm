export module semantic_nested_args_typehead;
export template<class... U> struct List {};
export template<template<class...> class C, class... T> int f(C<T...>) {
  return 36 + (sizeof(T) + ... + 0);
}

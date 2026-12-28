export module semantic_nested_args_bad_typehead;
export template<template<class...> class C, class... T> int f(C<T...>) {
  return 36 + (sizeof(T) + ... + 0);
}

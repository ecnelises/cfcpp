export module semantic_apply_head_bad_prefix;
export template<class F, class... U>
concept Accept = sizeof(F) == 1 && sizeof...(U) == 2;
export template<template<class, class...> concept C, class... Ts>
  requires C<char, Ts...>
int eval() {
  return 42;
}

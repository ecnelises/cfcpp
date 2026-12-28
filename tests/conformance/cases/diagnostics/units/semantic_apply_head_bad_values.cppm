export module semantic_apply_head_bad_values;
export template<template<int...> concept C, int... Ts>
  requires C<Ts...>
int eval() {
  return 42;
}

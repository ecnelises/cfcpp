export module semantic_apply_head_arithmetic;
export template<int... N>
concept Accept = (N + ... + 0) == 6;
export template<template<int...> concept C, int... Ts>
  requires C<(2 * Ts)...>
int eval() {
  return 42;
}

export module semantic_apply_head_sizes;
export template<int... N>
concept Accept = (N + ... + 0) == 6;
export template<template<int...> concept C, class... Ts>
  requires C<sizeof(Ts)...>
int eval() {
  return 42;
}

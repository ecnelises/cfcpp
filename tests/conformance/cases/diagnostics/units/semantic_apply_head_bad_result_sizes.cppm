export module semantic_apply_head_bad_result_sizes;
export template<class F, int... N>
concept Accept = sizeof(F) == 4 && (N + ... + 0) == 6;
export template<template<class, int...> concept C, class... Ts>
  requires requires(int x) {
    { x } -> C<sizeof(Ts)...>;
  }
int eval() {
  return 42;
}

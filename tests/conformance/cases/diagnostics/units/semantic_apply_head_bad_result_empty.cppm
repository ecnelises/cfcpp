export module semantic_apply_head_bad_result_empty;
export template<class F, class... U>
concept Accept = sizeof(F) == 4 && sizeof...(U) == 0;
export template<template<class, class...> concept C, class... Ts>
  requires requires(int x) {
    { x } -> C<Ts...>;
  }
int eval() {
  return 42;
}

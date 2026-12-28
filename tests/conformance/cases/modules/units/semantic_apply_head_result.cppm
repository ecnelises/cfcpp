export module semantic_apply_head_result;
export template<template<class, class...> concept C, class... Ts>
  requires requires(int x) {
    { x } -> C<Ts...>;
  }
int eval() {
  return 42;
}

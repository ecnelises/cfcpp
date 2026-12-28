export module semantic_apply_head_bad_result;
export template<template<class, class...> concept C, class... Ts>
  requires requires(int x) {
    { x } -> C<Ts...>;
  }
int eval() {
  return 42;
}

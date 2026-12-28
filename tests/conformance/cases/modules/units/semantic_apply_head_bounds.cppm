export module semantic_apply_head_bounds;
export template<class... U>
concept Accept = (sizeof(U) + ... + 0) == 24;
export template<template<class...> concept C, class... Ts>
  requires C<int[sizeof(Ts)]...>
int eval() {
  return 42;
}

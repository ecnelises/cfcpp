export module semantic_apply_head_repeat;
export template<class... U>
concept Accept = sizeof...(U) == 4;
export template<template<class...> concept C, class... Ts>
  requires C<Ts..., Ts...>
int eval() {
  return 42;
}

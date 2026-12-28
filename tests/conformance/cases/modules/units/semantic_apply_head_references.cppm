export module semantic_apply_head_references;
export template<class... U>
concept Accept = sizeof...(U) == 2;
export template<template<class...> concept C, class... Ts>
  requires C<const Ts &...>
int eval() {
  return 42;
}

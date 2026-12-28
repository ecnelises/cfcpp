export module semantic_apply_head_empty;
export template<template<class...> concept C, class... Ts>
  requires C<Ts...>
int eval() {
  return 42;
}

export module semantic_apply_head_bad_nested;
export template<class... U>
concept Accept = sizeof...(U) == 2;
export template<template<class...> concept C, class... Ts>
  requires requires { requires C<Ts...>; }
int eval() {
  return 42;
}

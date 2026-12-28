export module semantic_apply_head_bad_arrays;
export template<template<class...> concept C, class... Ts>
  requires C<Ts[2]...>
int eval() {
  return 42;
}

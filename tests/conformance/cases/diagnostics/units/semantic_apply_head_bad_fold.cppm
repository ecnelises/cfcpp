export module semantic_apply_head_bad_fold;
export template<template<class, class...> concept C, class... Ts>
  requires(C<Ts, Ts...> && ...)
int eval() {
  return 42;
}

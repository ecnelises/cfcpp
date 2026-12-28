export module semantic_apply_head_bad_classes;
export template<class U> struct Box {};
export template<template<class...> concept C, class... Ts>
  requires C<Box<Ts>...>
int eval() {
  return 42;
}

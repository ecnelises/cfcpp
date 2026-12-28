export module semantic_empty_head_bad_types;
export template<class... U>
concept Check = sizeof...(U) == 1;
export template<template<class... T> concept C>
  requires C<>
int test() {
  return 42;
}

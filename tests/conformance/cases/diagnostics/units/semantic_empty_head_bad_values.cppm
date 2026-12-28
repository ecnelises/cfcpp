export module semantic_empty_head_bad_values;
export template<int... N>
concept Check = sizeof...(N) == 1;
export template<template<int... M> concept C>
  requires C<>
int test() {
  return 42;
}

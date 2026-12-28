export module semantic_empty_head_bad_constant;
export template<int N = 8>
concept Check = N == 8;
export template<template<int N = 4> concept C>
  requires C<>
int test() {
  return 42;
}

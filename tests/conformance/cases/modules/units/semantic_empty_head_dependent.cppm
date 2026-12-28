export module semantic_empty_head_dependent;
export template<class U, int N>
concept Check = N == 2 && sizeof(U) == 2;
export template<template<class U = short, int N = sizeof(U)> concept C>
  requires C<>
int test() {
  return 42;
}

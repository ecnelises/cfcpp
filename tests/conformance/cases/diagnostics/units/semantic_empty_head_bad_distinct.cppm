export module semantic_empty_head_bad_distinct;
export template<class U = short>
concept Check = sizeof(U) == 2;
export template<template<class T = int> concept C>
  requires C<>
int test() {
  return 42;
}

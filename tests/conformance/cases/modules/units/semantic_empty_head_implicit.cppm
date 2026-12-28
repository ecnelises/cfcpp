export module semantic_empty_head_implicit;
export template<class U>
concept Check = sizeof(U) == 4;
export template<template<class T = int> concept C>
  requires C<>
int test() {
  return 42;
}

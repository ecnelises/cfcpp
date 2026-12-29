export module semantic_class_scope_template_head;
export template<class T> struct S {};
export template<template<class> class Z> struct X {
  using P = int;
  int f() const { return sizeof(typename X<Z>::P) + 38; }
};

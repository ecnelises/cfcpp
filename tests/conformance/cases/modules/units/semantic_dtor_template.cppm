export module semantic_dtor_template;
export template<template<class> class C, class T> void end(C<T> *p) {
  p->~C<T>();
}

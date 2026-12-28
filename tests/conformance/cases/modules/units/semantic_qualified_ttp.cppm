export module semantic_qualified_ttp;
export template<template<class> class C, class T> constexpr int count() {
  return C<T>::n;
}

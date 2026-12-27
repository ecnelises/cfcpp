export module semantic_concept_head;

export template<class T, int N = 8> concept Width = sizeof(T) == N;
export template<class T, template<class, int = 4> concept Matches>
concept DefaultWidth = Matches<T>;
export template<int N, template<class, int = N> concept Matches, class T>
concept GivenWidth = Matches<T>;
export template<template<class, int> concept C, class T>
  requires C<T, 4>
constexpr int checked(T t) { return t; }

export module semantic_concept_argument;

export template<class T> concept Sized = sizeof(T) > 0;
export template<class T> concept Small = Sized<T> && sizeof(T) <= 4;
export template<class T, template<class> concept P> concept Apply = P<T>;
export template<template<class> concept Sized, class T>
concept Forward = Apply<T, Sized>;
export template<class T, template<class, template<class> concept P> concept Test,
                template<class> concept C>
concept Nested = Test<T, C>;
export template<class T> requires Apply<T, Sized>
constexpr int rank(T) { return 1; }
export template<class T> requires Small<T>
constexpr int rank(T) { return 21; }
export template<class T> requires Sized<T>
constexpr int pick(T) { return 2; }
export template<class T> requires Forward<Small, T>
constexpr int pick(T) { return 21; }

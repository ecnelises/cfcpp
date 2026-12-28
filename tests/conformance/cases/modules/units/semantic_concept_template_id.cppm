export module semantic_concept_template_id;
export template<class T> struct Box { T value; };
export template<class T> using Alias = Box<T>;
export template<class T> concept Small = sizeof(T) == 4;
export template<template<class> class C, class T>
concept Wrap = Small<C<T>>;
export template<template<class> class C, class T>
concept Forward = Wrap<C, T>;
export template<class T> concept Set = Forward<Box, T> && Wrap<Alias, T>;
export template<class T> requires Set<T>
constexpr int rank(T) { return 42; }

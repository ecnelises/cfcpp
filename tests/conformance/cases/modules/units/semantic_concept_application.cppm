export module semantic_concept_application;

export template<class T> concept Wide = sizeof(T) >= 4;
export template<template<class> concept Test, class T> requires Test<T>
struct Box { T item; };
export template<class T> using Large = Box<Wide, T>;
export template<class T, template<class> concept C> using Satisfying = Box<C, T>;

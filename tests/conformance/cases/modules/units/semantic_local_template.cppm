export module semantic_local_template;
export template<template<class> class F, class T> concept HasValue =
    requires(F<T> &x) { x.value; };

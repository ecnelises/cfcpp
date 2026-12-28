export module semantic_template_head_name;

export template<class T> struct Cell { T item; };
export template<class T> using Array = T[2];
export template<template<template<class> class, class> class Apply, class T>
using Named = Apply<Cell, T>;
export template<template<template<class> class, class> class Apply, class T>
using Pair = Apply<Array, T>;

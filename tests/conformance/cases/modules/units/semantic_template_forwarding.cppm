export module semantic_template_forwarding;

export template<class T> struct Cell { T item; };
export template<template<class> class A, template<class> class B = A,
                template<class> class C = B>
using Forward = C<int>;
export template<template<class> class Outer,
                template<class, template<class> class Inner = Outer> class Store>
using Nested = Store<int>;
export template<template<class, template<class> class P = Cell> class Store>
using Fixed = Store<int>;

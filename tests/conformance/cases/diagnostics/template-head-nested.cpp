/* cf-test
purpose = "A nested parameter declared as a type cannot become a constant in the definition."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<template<class> class C> struct A;
template<template<int> class D> struct A {}; // cf-fail

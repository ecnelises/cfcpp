/* cf-test
purpose = "A class template must distinguish type parameters from template template parameters."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct A;
template<template<class> class F> struct A {}; // cf-fail

/* cf-test
purpose = "A template requiring an integer parameter does not match a type template parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.template"
*/
template<int N> struct X {};
template<template<class> class C> struct Use {};
Use<X> invalid; // cf-fail

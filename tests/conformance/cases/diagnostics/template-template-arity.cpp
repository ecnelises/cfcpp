/* cf-test
purpose = "A template that requires two arguments cannot satisfy a unary template parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.template"
*/
template<class T, class U> struct Pair {};
template<template<class> class C> struct Use {};
Use<Pair> invalid; // cf-fail

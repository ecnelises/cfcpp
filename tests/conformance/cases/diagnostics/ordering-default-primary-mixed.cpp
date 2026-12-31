/* cf-test
purpose = "Compare template and ordinary type parameters by position."
clauses = ["temp.spec.partial.general", "temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec"]
*/
template<template<class> class T, class A> struct Choice {};
template<template<class> class U, class V> struct Choice<U, V> {}; // cf-fail
int main() { return 42; }

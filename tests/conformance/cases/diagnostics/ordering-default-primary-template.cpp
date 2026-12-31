/* cf-test
purpose = "Reject a renamed template template parameter."
clauses = ["temp.spec.partial.general", "temp.spec", "temp.arg.template"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.spec", "temp.arg.template"]
*/
template<template<class> class X> struct Choice {};
template<template<class> class Y> struct Choice<Y> {}; // cf-fail
int main() { return 42; }

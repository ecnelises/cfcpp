/* cf-test
purpose = "Reject a scoped enumeration where an implicit integral conversion is required."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.template"
*/
enum class E { n = 42 };
template<int N> struct X {};
template<template<E> class T> struct Y {};
Y<X> both; // cf-fail
int main() { return 41 + sizeof(both); }

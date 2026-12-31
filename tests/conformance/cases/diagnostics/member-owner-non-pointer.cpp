/* cf-test
purpose = "Require a member pointer when deducing a class template from the argument."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
template<template<class> class X, class T> int choose(T X<T>::*) { return 42; }
int main() { return choose(42); } // cf-fail

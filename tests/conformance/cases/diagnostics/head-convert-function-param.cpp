/* cf-test
purpose = "Retain parameter types when adjusting to a function pointer."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template"
*/
template<int (*F)(long)> struct Apply {};
template<template<int F(int)> class T> struct Holder {};
Holder<Apply> bad; // cf-fail
int main() { return sizeof(bad); }

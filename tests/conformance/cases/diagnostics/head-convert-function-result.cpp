/* cf-test
purpose = "Retain the function result type during parameter adjustment."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template"
*/
template<long (*F)(int)> struct Apply {};
template<template<int F(int)> class T> struct Holder {};
Holder<Apply> bad; // cf-fail
int main() { return sizeof(bad); }

/* cf-test
purpose = "Preserve element types when decaying an array parameter."
clauses = ["temp.arg.template"]
mode = "diagnose"
code = "E.template"
*/
template<short *P> struct Given {};
template<template<int P[]> class T> struct Holder {};
Holder<Given> bad; // cf-fail
int main() { return sizeof(bad); }

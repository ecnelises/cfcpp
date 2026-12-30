/* cf-test
purpose = "Reject different parameter types hidden by function aliases."
clauses = ["temp.param"]
mode = "diagnose"
code = "E.template"
*/
using Fn = void(int);
using Other = void(double);
template<Fn *F> struct Apply {};
template<template<Other> class T> struct Holder {};
Holder<Apply> bad; // cf-fail
int main() { return sizeof(bad); }

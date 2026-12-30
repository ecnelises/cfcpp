/* cf-test
purpose = "Let narrowing into an unsigned parameter make a requirement false."
clauses = ["temp.arg.template", "expr.prim.req"]
mode = "run"
result = 42
*/
template<unsigned N> struct X {};
template<template<int> class T, int N>
concept Can = requires { typename T<N>; };
static_assert(Can<X, 12> && !Can<X, -1>);
int main() { return 42; }

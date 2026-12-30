/* cf-test
purpose = "Test the actual argument conversion in a type requirement."
clauses = ["temp.arg.template", "expr.prim.req"]
mode = "run"
result = 42
*/
template<short N> struct X {};
template<template<int> class T, int N>
concept Can = requires { typename T<N>; };
static_assert(Can<X, 123> && !Can<X, 40000>);
int main() { return 42; }

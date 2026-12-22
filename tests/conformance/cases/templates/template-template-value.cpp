/* cf-test
purpose = "The parameter list of a template template parameter can mix types and non-type arguments."
clauses = ["temp.arg.template","temp.param"]
mode = "run"
result = 42
*/
template<class T, int N> struct Block { T x[N]; };
template<template<class, int> class C> struct Owner { C<int, 2> data; };
int main() {
    Owner<Block> a{{{22,20}}};
    return a.data.x[0] + a.data.x[1];
}

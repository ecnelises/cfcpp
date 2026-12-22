/* cf-test
purpose = "A template with additional defaulted parameters can be used as a default argument for a unary template parameter."
clauses = ["temp.arg.template","temp.param"]
mode = "run"
result = 42
*/
template<class T, class V = int> struct Pair {
    T first;
    V second;
};
template<template<class> class Product = Pair> struct Container {
    Product<int> pair;
};
int main() {
    Container<> c{{18,24}};
    return c.pair.first + c.pair.second;
}

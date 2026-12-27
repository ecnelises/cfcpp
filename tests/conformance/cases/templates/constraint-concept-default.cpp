/* cf-test
purpose = "Resolve qualified concept arguments and defaults at their declaration and compose type and constant argument mappings."
clauses = ["temp.constr.normal", "temp.constr.order", "temp.arg.template", "temp.param"]
mode = "run"
years = [26]
result = 42
*/
namespace predicates {
template<class T> concept Sized = sizeof(T) > 0;
template<class T, int N> concept Fits = sizeof(T) == N;
template<class T, template<class> concept C = Sized,
         template<class> concept Alias = C>
concept Indirect = Alias<T *>;
}
template<class> concept Sized = false;
template<template<class, int> concept C, class T, int N>
concept Apply = C<T, N>;
template<class T> requires predicates::Indirect<T>
int f(T) { return 1; }
template<class T> requires (predicates::Sized<T *> && sizeof(T) == 4)
int f(T) { return 20; }
template<class T> requires Apply<predicates::Fits, T, 4>
int g(T) { return 2; }
template<class T> requires (predicates::Fits<T, 4> && sizeof(T) > 0)
int g(T) { return 22; }
int main() { return f(0) + g(0); }

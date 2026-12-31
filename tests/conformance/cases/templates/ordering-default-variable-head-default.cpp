/* cf-test
purpose = "Apply a template parameter default in variable partial ordering."
clauses = ["temp.spec.partial.order", "temp.arg.template"]
mode = "run"
result = 1
[cxx20]
clauses = ["temp.class.order", "temp.arg.template"]
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class> inline constexpr int select = 0;
template<template<class, class = int> class X, class T>
inline constexpr int select<X<T>> = 1;
template<template<class, class> class X, class T, class U>
inline constexpr int select<X<T, U>> = 42;
int main() { return select<Box<int>>; }

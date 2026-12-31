/* cf-test
purpose = "Constrain an otherwise identical template template parameter."
clauses = ["temp.spec.partial.general", "temp.constr.order", "temp.arg.template"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order", "temp.arg.template"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<template<class> class X> inline constexpr int result = 0;
template<template<class> class X>
  requires C<X<int>>
inline constexpr int result<X> = 42;
int main() { return 42; }

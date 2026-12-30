/* cf-test
purpose = "A qualified alias to the requested type remains compatible even when it shares an inner parameter name."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
namespace V {
using T = int;
}
template<class T, V::T... I> struct Z {
  static constexpr int n = (0 + ... + I);
};
template<template<class U, int...> class C> using G = C<int, 20, 22>;
int main() { return G<Z>::n; }

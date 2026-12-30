/* cf-test
purpose = "A qualified alias to short in the provided head does not denote the inner type parameter or match a fixed int pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
namespace V {
using T = short;
}
template<class T, V::T... I> struct Z {
  static constexpr int n = (0 + ... + I);
};
template<template<class U, int...> class C> using G = C<int, 20, 22>;
int main() { return G<Z>::n; } // cf-fail

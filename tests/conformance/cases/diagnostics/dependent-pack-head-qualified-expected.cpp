/* cf-test
purpose = "A qualified alias to short in the expected head does not denote the inner type parameter or match a fixed int pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
*/
namespace V {
using U = short;
}
template<class T, int... I> struct Z {
  static constexpr int n = (0 + ... + I);
};
template<template<class U, V::U...> class C> using G = C<int, 20, 22>;
int main() { return G<Z>::n; } // cf-fail

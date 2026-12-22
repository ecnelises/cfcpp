/* cf-test
purpose = "A nested alias participates in deduction against a nested class specialization"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <class T> struct S {
  T n;
};
template <class T> using Wrap = S<T>;
template <class T> int f(S<Wrap<T>> x) { return x.n.n; }
int main() { return f(S<S<int>>{{42}}); }

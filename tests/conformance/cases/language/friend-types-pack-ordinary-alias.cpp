/* cf-test
purpose = "Expand template friend specifiers with identical aliases."
clauses = ["class.friend", "temp.variadic", "temp.alias"]
mode = "run"
result = 42
years = [26]
*/
template <class... T> class X {
  friend T...;
  int n = 42;
};
struct A;
using Alias = A;
struct A {
  static int get(X<A, Alias> x) { return x.n; }
};
int main() { return A::get({}); }

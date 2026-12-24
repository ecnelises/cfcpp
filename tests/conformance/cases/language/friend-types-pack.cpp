/* cf-test
purpose = "Grant access to every class in a type parameter pack."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class... T> class X {
  friend T...;
  int n = 21;
};
struct A;
struct B;
using Y = X<A, B>;
struct A {
  static int get(Y x) { return x.n; }
};
struct B {
  static int get(Y x) { return x.n; }
};
int main() { return A::get({}) + B::get({}); }

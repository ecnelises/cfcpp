/* cf-test
purpose = "Combine an expansion with explicit elaborated and simple names."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
struct A;
template <class... Ts> class X {
  friend A, Ts..., struct C;
  int n = 14;
};
struct B;
using Y = X<B>;
struct A {
  static int get(Y x) { return x.n; }
};
struct B {
  static int get(Y x) { return x.n; }
};
struct C {
  static int get(Y x) { return x.n; }
};
int main() { return A::get({}) + B::get({}) + C::get({}); }

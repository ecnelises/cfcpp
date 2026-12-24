/* cf-test
purpose = "Grant access to one indexed type and an ordinary class."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
struct A;
template <class... Ts> class X {
  friend Ts...[1], A;
  int n = 42;
};
struct B {
  static int get(X<int, B> x) { return x.n; }
};
int main() { return B::get({}); }

/* cf-test
purpose = "Expand the same pack in two different friend type specifiers."
clauses = ["class.friend", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <class T> struct A;
template <class T> struct B;
template <class... Ts> class X {
  friend A<Ts>..., B<Ts>...;
  int n = 21;
};
template <class T> struct A {
  static int get(X<int, long> x) { return x.n; }
};
template <class T> struct B {
  static int get(X<int, long> x) { return x.n; }
};
int main() { return A<int>::get({}) + B<long>::get({}); }

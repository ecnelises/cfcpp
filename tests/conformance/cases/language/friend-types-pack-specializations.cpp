/* cf-test
purpose = "Repeat the complete template-id in each friend specifier."
clauses = ["class.friend", "temp.variadic", "temp.friend"]
mode = "run"
result = 42
years = [26]
*/
template <class T> struct A;
template <class... Ts> class X {
  friend A<Ts>...;
  int n = 21;
};
template <class T> struct A {
  static int get(X<int, long> x) { return x.n; }
};
int main() { return A<int>::get({}) + A<long>::get({}); }

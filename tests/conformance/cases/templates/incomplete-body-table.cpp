/* cf-test
purpose = "Resolve a static array initialized during recursive demand."
clauses = ["temp.inst", "class.static.data"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return table[1]; }
  static constexpr int table[2] = {2, 42};
};
int test() {
  constexpr int v = A<X>::f();
  static_assert(v == 42);
  return v;
}
struct X {
  int i;
};
int main() { return test(); }

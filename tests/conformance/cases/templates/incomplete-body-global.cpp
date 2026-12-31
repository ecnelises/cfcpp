/* cf-test
purpose = "Preserve a previously declared constant across the nested evaluation."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return k; }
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

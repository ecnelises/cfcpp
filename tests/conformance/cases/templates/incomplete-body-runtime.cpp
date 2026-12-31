/* cf-test
purpose = "Execute the same chain at runtime after class completion."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return h(); }
  static constexpr int h() { return "X"[0] - 46; }
};
int test() { return A<X>::f(); }
struct X {
  int i;
};
int main() { return test(); }

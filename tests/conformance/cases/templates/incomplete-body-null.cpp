/* cf-test
purpose = "Check the null pointer of an incomplete specialization."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return p == nullptr ? 42 : 40; }
  static constexpr T *p = nullptr;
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

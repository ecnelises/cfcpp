/* cf-test
purpose = "Instantiate a local class in the demanded body."
clauses = ["temp.inst", "class.local"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() {
    struct R {
      constexpr int h() { return 42; }
    };
    return R{}.h();
  }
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

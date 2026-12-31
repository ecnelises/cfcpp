/* cf-test
purpose = "Compute the size of a pointer while the pointee is incomplete."
clauses = ["temp.inst", "expr.sizeof"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return sizeof(T *) + 34; }
};
int test() {
  static_assert(A<X>::f() == 42);
  return 42;
}
struct X {
  int i;
};
int main() { return test(); }

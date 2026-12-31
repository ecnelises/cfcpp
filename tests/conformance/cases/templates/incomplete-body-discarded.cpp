/* cf-test
purpose = "Discard the branch that needs a complete template argument."
clauses = ["temp.inst", "stmt.if"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() {
    if constexpr (false) {
      return sizeof(T);
    }
    return 42;
  }
};
int test() {
  static_assert(A<X>::f() == 42);
  return 42;
}
struct X {
  int i;
};
int main() { return test(); }

/* cf-test
purpose = "Honor an explicit variant initializer and destructor."
clauses = ["class.base.init","class.union.anon"]
mode = "run"
result = 42
*/
struct T {
  T() = delete;
  int n;
  T(int v) : n(v) {}
  ~T() {}
};
struct S {
  union {
    T x;
  };
  S() : x(42) {}
  ~S() { x.~T(); }
};
int main() {
  S s;
  return s.x.n;
}

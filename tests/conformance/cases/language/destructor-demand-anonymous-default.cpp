/* cf-test
purpose = "Select a default member initializer from the anonymous union."
clauses = ["class.base.init","class.union.anon"]
mode = "run"
result = 42
*/
struct T {
  T() = delete;
};
struct S {
  union {
    T x;
    int n = 42;
  };
  S() {}
};
int main() {
  S s;
  return s.n;
}

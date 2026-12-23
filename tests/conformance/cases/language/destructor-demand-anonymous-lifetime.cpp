/* cf-test
purpose = "Start the lifetime of the chosen scalar after an empty constructor."
clauses = ["class.base.init","class.union.anon"]
mode = "run"
result = 42
*/
struct T {
  T() = delete;
  ~T() {}
};
struct S {
  union {
    T x;
    int n;
  };
  S() {}
  ~S() {}
};
int main() {
  S s;
  s.n = 42;
  return s.n;
}

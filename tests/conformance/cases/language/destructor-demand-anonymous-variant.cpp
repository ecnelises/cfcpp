/* cf-test
purpose = "Leave an anonymous variant with no default constructor inactive."
clauses = ["class.base.init","class.union.anon"]
mode = "run"
result = 42
*/
struct T {
  T(int) {}
};
struct S {
  union {
    T x;
  };
  S() {}
};
int main() {
  S s;
  return 42;
}

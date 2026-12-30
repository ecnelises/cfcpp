/* cf-test
purpose = "Retain the non-throwing exception specification of the function."
clauses = ["dcl.spec.auto", "except.spec"]
mode = "run"
result = 42
*/
struct Base {};
struct A : Base {
  static int f(int x) noexcept { return x + 1; }
};

int main() {
  int (*cb)(int) noexcept = A{}.f;
  return cb(41);
}

/* cf-test
purpose = "A local member function has an independent return deduction scope."
clauses = ["dcl.spec.auto", "class.local"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (false) {
    struct L {
      auto f() { return 42; }
    };
  }
  return 42;
}

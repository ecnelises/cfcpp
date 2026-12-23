/* cf-test
purpose = "Permit a static assertion inside an anonymous union."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
int main() {
  union {
    static_assert(1);
    int n;
    double d;
  };
  n = 42;
  return n;
}

/* cf-test
purpose = "Copy the active variant during trivial assignment."
clauses = ["class.union.anon","class.copy.assign"]
mode = "run"
result = 42
*/
struct S {
  union {
    int a;
    int b;
  };
};
int main() {
  S x{.a = 1};
  S y{.b = 42};
  x = y;
  return x.b;
}

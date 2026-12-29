/* cf-test
purpose = "Nested records of a local class can name its fields."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
int main() {
  struct A {
    int n;
    struct B {
      decltype(n) x;
    };
  };
  return A::B{42}.x;
}

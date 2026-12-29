/* cf-test
purpose = "Find an enclosing anonymous union field."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
struct A {
  union {
    int n;
    double d;
  };
  struct B {
    decltype(n) x;
  };
};
int main() { return A::B{42}.x; }

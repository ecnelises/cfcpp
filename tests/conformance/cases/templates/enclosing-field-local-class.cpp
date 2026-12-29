/* cf-test
purpose = "Look up the method owner from a local class."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
struct A {
  int n;
  int f() {
    struct B {
      decltype(n) x;
    };
    return B{42}.x;
  }
};
int main() { return A{}.f(); }

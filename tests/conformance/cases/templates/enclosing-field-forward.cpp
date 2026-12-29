/* cf-test
purpose = "Resolve the field in a separately defined nested class."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B;
};
struct A::B {
  decltype(n) x;
};
int main() { return A::B{42}.x; }

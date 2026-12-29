/* cf-test
purpose = "Resolve an enclosing field in a separately defined method."
clauses = ["class.nest"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    int f();
  };
};
int A::B::f() { return sizeof(n) + 38; }
int main() { return A::B{}.f(); }

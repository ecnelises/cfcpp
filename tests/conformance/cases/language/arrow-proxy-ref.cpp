/* cf-test
purpose = "An lvalue proxy may delegate through a prvalue of its own type"
clauses = ["over.ref","over.match.funcs"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int n;
};
struct P {
  A *p;
  P operator->() & { return *this; }
  A *operator->() && { return p; }
};
int main() {
  A a{42};
  P p{&a};
  return p->n;
}

/* cf-test
purpose = "Destroy a materialized arrow result once at the full-expression boundary"
clauses = ["over.ref","class.temporary"]
mode = "run"
result = 42
hosted = false
*/
int calls = 0;
struct A {
  int n;
};
struct P {
  A *p;
  ~P() { ++calls; }
  A *operator->() const { return p; }
};
struct Q {
  A *p;
  P operator->() const { return {p}; }
};
int main() {
  A a{41};
  Q q{&a};
  int n = q->n;
  return n + calls;
}

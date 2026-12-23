/* cf-test
purpose = "A reference member disqualifies the union from standard-layout inspection."
clauses = ["class.mem","class.union","class.prop"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
struct A {
  int n;
  int &m;
};
struct B {
  int n;
  int *m;
};
union U {
  A a;
  B b;
};
int main() {
  int x = 0;
  U u{{42, x}};
  return u.b.n; // cf-fail
}

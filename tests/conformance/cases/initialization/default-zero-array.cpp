/* cf-test
purpose = "Zero initialization of a class reaches all subobjects of a nested array."
clauses = ["dcl.init","class.default.ctor"]
mode = "run"
result = 42
hosted = true
*/
struct T {
  int n;
};
struct X {
  T a[2];
};
int main() {
  auto p = new X();
  int n = p->a[0].n + p->a[1].n;
  delete p;
  return 42 + n;
}

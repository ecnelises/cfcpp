/* cf-test
purpose = "Resolve a pointer-to-member overload from an operator parameter."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
struct A {
  int n = 40;
  int f(int n) { return this->n + n; }
  int f() { return 0; }
};
struct S {
  int operator|(int (A::*m)(int)) {
    A a;
    return (a.*m)(2);
  }
};
int main() { return S{} | &A::f; }

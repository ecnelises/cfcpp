/* cf-test
purpose = "Select the initializer of a class member against its constructor parameter."
clauses = ["over.match.copy", "class.ctor"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
struct D {
  C c = f;
};
int main() { return D{}.c.n; }

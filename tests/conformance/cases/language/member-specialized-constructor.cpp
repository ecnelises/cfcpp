/* cf-test
purpose = "Define an ordinary constructor using an alias as qualifier."
clauses = ["class.qual", "class.ctor"]
mode = "run"
result = 42
*/
struct A {
  A();
  int n;
};
using B = A;
B::A() : n(42) {}
int main() { return A{}.n; }

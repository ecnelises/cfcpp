/* cf-test
purpose = "Declarations in two namespaces share one C object and one C function but retain their own default arguments."
clauses = ["dcl.link", "dcl.fct.default"]
mode = "run"
result = 42
*/
namespace A {
extern "C" int total;
extern "C" int add(int n = 10);
}
namespace B {
extern "C" {
int total;
int add(int n = 32) { return total += n; }
}
}
int main() {
  if (&A::total != &B::total || &A::add != &B::add)
    return 1;
  if (A::add() != 10 || A::total != 10)
    return 2;
  B::add();
  return A::total;
}

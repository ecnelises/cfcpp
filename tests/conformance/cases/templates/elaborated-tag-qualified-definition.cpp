/* cf-test
purpose = "Complete a class declared in a namespace."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct S;
}
struct N::S {
  int n;
};
int main() {
  N::S s{42};
  return s.n;
}

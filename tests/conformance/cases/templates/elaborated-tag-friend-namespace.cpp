/* cf-test
purpose = "Make a friend class name available in its namespace through a second class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace N {
struct A {
  friend struct S;
};
struct B {
  struct S *p;
};
} // namespace N
N::S *x;
int main() { return x ? 1 : 42; }

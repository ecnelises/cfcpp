/* cf-test
purpose = "A local extern names a namespace variable without introducing it into enclosing ordinary lookup."
clauses = ["basic.link", "dcl.stc"]
mode = "run"
result = 42
*/
int x = 42;
namespace N {
int *address() {
  extern int x;
  return &x;
}
int before() { return x; }
int x = 1;
int after() {
  extern int x;
  return x;
}
} // namespace N
int main() {
  if (N::address() != &N::x || N::after() != 1)
    return 1;
  return N::before();
}

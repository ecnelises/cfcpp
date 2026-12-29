/* cf-test
purpose = "The owner of a member function pointer is a type."
clauses = ["basic.lookup.qual", "dcl.mptr"]
mode = "run"
result = 42
*/
struct M {
  int f() { return 42; }
};
struct X {
  int M;
  int (M::*p)() = &::M::f;
};
int main() {
  struct M m;
  return (m.*X{}.p)();
}

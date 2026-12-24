/* cf-test
purpose = "Propagate a byte through an aggregate initializer and field."
clauses = ["basic.indet", "dcl.init.aggr"]
mode = "run"
result = 42
*/
struct S {
  unsigned char x;
  int n;
};
int main() {
  unsigned char u;
  S s{u, 42};
  unsigned char y = s.x;
  return s.n;
}

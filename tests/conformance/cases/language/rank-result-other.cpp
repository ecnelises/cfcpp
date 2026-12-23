/* cf-test
purpose = "A converted short lvalue can initialize a distinct temporary int"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct L {
  short n;
  operator short &() { return n; }
};
int f(int &&x) { return x; }
int main() {
  L l{42};
  return f(l);
}

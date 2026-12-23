/* cf-test
purpose = "A prvalue result prefers an rvalue-reference parameter even for an lvalue source"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct X {
  int n;
  operator int() { return n; }
};
int f(int &&x) { return x; }
int f(const int &) = delete;
int main() {
  X x{42};
  return f(x);
}

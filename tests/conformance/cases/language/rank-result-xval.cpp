/* cf-test
purpose = "An xvalue result prefers an rvalue-reference parameter even for an lvalue source"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct X {
  int n;
  operator int &&() { return static_cast<int &&>(n); }
};
int f(int &&x) { return x; }
int f(const int &) = delete;
int main() {
  X x{42};
  return f(x);
}

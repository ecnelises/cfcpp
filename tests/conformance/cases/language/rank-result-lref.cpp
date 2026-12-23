/* cf-test
purpose = "Do not bind a converted lvalue to an rvalue reference of its type"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct L {
  int n;
  operator int &() { return n; }
};
int f(int &x) { return x + 1; }
int f(int &&) = delete;
int main() { return f(L{41}); }

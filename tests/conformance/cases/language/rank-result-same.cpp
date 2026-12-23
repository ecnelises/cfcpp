/* cf-test
purpose = "A converted mutable lvalue prefers the less qualified reference"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct L {
  int n;
  operator int &() { return n; }
};
int f(int &x) { return x; }
int f(const int &) = delete;
int main() { return f(L{42}); }

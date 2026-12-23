/* cf-test
purpose = "Do not bind a converted const lvalue to a const rvalue reference"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct L {
  int n;
  operator const int &() { return n; }
};
int f(const int &x) { return x; }
int f(const int &&) = delete;
int main() { return f(L{42}); }

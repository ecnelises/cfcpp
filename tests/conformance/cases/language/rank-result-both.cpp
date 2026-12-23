/* cf-test
purpose = "Use ref-qualified conversions to select opposite reference overloads"
clauses = ["dcl.init.ref","over.ics.rank"]
mode = "run"
result = 42
*/
struct X {
  int n;
  operator int &() & { return n; }
  operator int &&() && { return static_cast<int &&>(n); }
};
int f(int &x) { return x; }
int f(int &&x) { return x + 2; }
int main() {
  X a{20};
  return f(a) + f(X{20});
}

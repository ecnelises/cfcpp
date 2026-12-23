/* cf-test
purpose = "Use a non-member compound assignment on a class reference."
clauses = ["over.match.oper","over.binary"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
X &operator+=(X &x, int n) {
  x.n += n;
  return x;
}
int main() {
  X x{1};
  return (x += 41).n;
}

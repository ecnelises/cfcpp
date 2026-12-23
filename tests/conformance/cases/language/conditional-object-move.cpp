/* cf-test
purpose = "Member access materializes the conditional object using the move constructor."
clauses = ["expr.cond", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X(int n = 0) : n(n) {}
  X(const X &x) : n(0) {}
  X(X &&x) : n(x.n + 1) {}
};
int main() {
  X x(41);
  return (true ? static_cast<X &&>(x) : X(0)).n;
}

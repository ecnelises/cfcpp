/* cf-test
purpose = "Prefer binding the new object to an rvalue reference even for a scalar lvalue source"
clauses = ["over.ics.rank","over.ics.user"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X(int i) : n(i) {}
};
int f(X &&x) { return x.n; }
int f(const X &) = delete;
int main() {
  int n = 42;
  return f(n);
}

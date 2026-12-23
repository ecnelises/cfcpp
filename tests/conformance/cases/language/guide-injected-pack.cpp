/* cf-test
purpose = "Expand a pack when generating the return and parameter types."
clauses = ["over.match.class.deduct","temp.local","temp.variadic"]
mode = "run"
result = 42
*/
template <class... T> struct X {
  int n;
  X(int i) : n(i) {}
  X(const X &base, int i) : n(base.n + i) {}
};
int main() {
  X<int, bool> first(20);
  X x(first, 22);
  X<int, bool> &v = x;
  return v.n;
}

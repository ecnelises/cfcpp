/* cf-test
purpose = "Recover a non-type template argument from the source object."
clauses = ["over.match.class.deduct","temp.local"]
mode = "run"
result = 42
*/
template <int N> struct X {
  int n;
  X(int i) : n(i) {}
  X(const X &base, int i) : n(base.n + i) {}
};
int main() {
  X<2> first(20);
  X x(first, 22);
  X<2> &v = x;
  return v.n;
}

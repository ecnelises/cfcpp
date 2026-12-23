/* cf-test
purpose = "Deduce from a member alias naming the current specialization."
clauses = ["over.match.class.deduct","temp.local"]
mode = "run"
result = 42
*/
template <class T> struct X {
  using Self = X;
  T n;
  X(T i) : n(i) {}
  X(const Self &base, int i) : n(base.n + i) {}
};
int main() {
  X<int> first(20);
  X x(first, 22);
  return x.n;
}

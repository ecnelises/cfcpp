/* cf-test
purpose = "Use a member operator parameter to specialize a reference-returning manipulator."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
struct Sink {
  int n = 40;
  Sink &operator<<(Sink &(*fn)(Sink &)) { return fn(*this); }
};
template <class T> T &twice(T &t) {
  t.n += 2;
  return t;
}
int main() {
  Sink s;
  s << twice;
  return s.n;
}

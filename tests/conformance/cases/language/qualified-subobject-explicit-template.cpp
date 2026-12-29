/* cf-test
purpose = "Supply function template arguments independently on both branches."
clauses = ["expr.ref", "temp.arg.explicit"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  template<class T> int fetch() const { return T(n); }
};
struct L : Base {};
struct R : Base {};
struct Pair : L, R {
  int answer() { return L::fetch<int>() + R::fetch<short>(); }
};
int main() {
  Pair p;
  p.L::n = 19;
  p.R::n = 23;
  return p.answer();
}

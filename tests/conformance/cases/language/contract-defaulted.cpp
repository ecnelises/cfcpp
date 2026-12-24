/* cf-test
purpose = "Check copy construction and assignment defaulted after their first declarations."
clauses = ["dcl.contract.func", "dcl.fct.def.default"]
mode = "run"
result = 42
years = [26]
*/
int step;
bool mark(int n) {
  step = step * 10 + n;
  return true;
}
struct T {
  int n;
  T(int x) : n(x) {}
  T(const T &x) pre(x.n > 0) post(n == x.n && mark(1));
  T &operator=(const T &x) post(r : &r == this && mark(2));
};
T::T(const T &y) = default;
T &T::operator=(const T &y) = default;
int main() {
  T t(42);
  T a = t;
  t = a;
  return step == 12 ? t.n : 0;
}

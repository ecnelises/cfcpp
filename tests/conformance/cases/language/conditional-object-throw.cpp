/* cf-test
purpose = "An exception from the selected copy reaches the caller of the conditional expression."
clauses = ["expr.cond", "class.copy.ctor", "except.throw"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  X(T value) : n(value) {}
  X(const X &value) { throw value.n; }
};
X<int> select(bool use, const X<int> &x) { return use ? x : X<int>(0); }
int main() {
  X<int> x(42);
  if (select(false, x).n)
    return 1;
  try {
    select(true, x);
  } catch (int n) {
    return n;
  }
  return 2;
}

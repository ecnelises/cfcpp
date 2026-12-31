/* cf-test
purpose = "Use a user-provided copy constructor even with a deleted scalar conversion."
clauses = ["expr.cond", "class.copy.ctor"]
mode = "run"
result = 42
*/
struct S {
  int i;
  S(int i) : i(i) {}
  S(const S &x) : i(x.i) {}
  operator int() const = delete;
};
int f(bool flag) {
  S s{42};
  const S c{42};
  S a = flag ? S{42} : c;
  return a.i;
}
int main() { return f(false) + f(true) - 42; }

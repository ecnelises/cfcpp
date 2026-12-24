/* cf-test
purpose = "Interleave list elements with the body and clean up on return"
clauses = ["stmt.expand", "class.temporary"]
mode = "run"
result = 42
years = [26]
*/
int order;
struct X {
  int i;
  X(int n) : i(n) { order = order * 10 + n; }
  ~X() { order = order * 10 + 9; }
  X(const X &) = delete;
};
int f() {
  template for (auto &&x : {X(1), X(2), X(3)}) {
    order = order * 10 + x.i;
    if (x.i == 2)
      return 42;
  }
  return 0;
}
int main() { return f() == 42 && order == 119229 ? 42 : 1; }

/* cf-test
purpose = "The selected copy is destroyed at the end of the containing full-expression."
clauses = ["expr.cond", "class.temporary", "class.copy.ctor"]
mode = "run"
result = 42
*/
int live = 0;
struct V {
  int n;
  V(int v) : n(v) { ++live; }
  V(const V &v) : n(v.n + 1) { ++live; }
  ~V() { --live; }
  int inspect() const { return live == 2 ? n : 0; }
};
int main() {
  V x(41);
  int r = (true ? x : V(0)).inspect();
  if (live != 1 || r != 42)
    return 1;
  return (false ? x : V(42)).inspect();
}

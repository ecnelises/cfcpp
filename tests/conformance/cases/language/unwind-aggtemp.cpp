/* cf-test
purpose = "Aggregate elements and expression temporaries unwind in reverse order of completion."
clauses = ["except.ctor","dcl.init.aggr"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct Part {
  int id;
  ~Part() { n = 10 * n + id; }
};
struct Box {
  Part one;
  int two;
};
int fail() { throw 42; }
int main() {
  try {
    Box b{{(Part{1}, 2)}, (Part{3}, fail())};
  } catch (int x) {
    return n == 321 ? x : 1;
  }
  return 2;
}

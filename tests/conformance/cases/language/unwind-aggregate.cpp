/* cf-test
purpose = "A completed class subobject is unwound when a later aggregate initializer fails."
clauses = ["except.ctor","dcl.init.aggr"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct Part {
  int id;
  ~Part() { n = n * 10 + id; }
};
struct Pair {
  Part left, right;
};
struct Object {
  Pair first;
  int last;
};
int fail() { throw 21; }
int main() {
  try {
    Object o{{{1}, {2}}, fail()};
  } catch (int x) {
    return x + n;
  }
  return 1;
}

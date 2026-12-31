/* cf-test
purpose = "Check brace elision in overload resolution for list arguments."
clauses = ["dcl.init.aggr", "dcl.init.list", "over.ics.list"]
mode = "run"
result = 42
*/
struct Pair {
  int x, y;
};
struct Row {
  Pair values[2];
};
struct Two {
  Pair a;
};
int f(Row x) { return x.values[1].x; }
int f(Two) { return 1; }
int main() { return f({Pair{12, 11}, Pair{42, 6}}); }

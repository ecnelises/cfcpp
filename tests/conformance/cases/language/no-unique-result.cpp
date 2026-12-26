/* cf-test
purpose = "An empty return value can initialize an overlapping member without overwriting a previously initialized sibling."
clauses = ["dcl.attr.nouniqueaddr", "class.base.init", "stmt.return"]
mode = "run"
result = 42
*/
int calls;
struct Empty {};
Empty make(Empty) {
  ++calls;
  return {};
}
struct Group {
  int value;
  [[no_unique_address]] Empty tag;
  Group(int n, Empty (*f)(Empty)) : value(n), tag(f({})) {}
};
int main() {
  Group a(19, make);
  struct Pair {
    int value;
    [[no_unique_address]] Empty tag;
  } b{23, make({})};
  return calls == 2 ? a.value + b.value : 0;
}

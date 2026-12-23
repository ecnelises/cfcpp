/* cf-test
purpose = "Evaluate default element initializers exactly once for each object in declaration order."
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
*/
int i;
struct Item {
  int n = ++i;
};
struct A {
  Item items[2]{{}, {}};
};
int main() {
  A a{};
  A b{};
  return a.items[1].n + b.items[1].n * 10;
}

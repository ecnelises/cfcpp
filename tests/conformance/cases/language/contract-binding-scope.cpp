/* cf-test
purpose = "Bind structured, attributed and multiple declarations inside a predicate without an implicit outer capture."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func", "dcl.struct.bind", "stmt.expand"]
years = [26]
mode = "run"
result = 42
*/
namespace lib { using Num = int; }
int main() {
  int x = 0;
  auto f = [=]() pre([] {
    int items[][2] = {{40, 2}};
    for (auto [x, y] : items)
      return x + y;
    return 0;
  }() == 42) pre([] {
    int items[] = {42};
    template for (auto x : items) { return x; }
    return 0;
  }() == 42) pre([] {
    int items[] = {40, 2};
    if (auto [x, y] = items; y)
      return x + y;
    return 0;
  }() == 42) pre([] {
    [[maybe_unused]] lib::Num y{40}, x{y + 2};
    return x;
  }() == 42) { return 42; };
  return f();
}

/* cf-test
purpose = "Handle break/continue to enclosing loops and template for inside generic lambdas."
clauses = ["stmt.expand", "expr.prim.lambda"]
years = [26]
mode = "run"
result = 42
*/
int main() {
  int total = 0;
  for (int i = 0; i < 3; ++i) {
    template for (auto v : {10, 11}) {
      if (i == 2 && v == 11)
        break;
      total += v;
    }
    if (i == 1)
      continue;
    total += 1;
  }
  auto lambda = [](auto &&seq) {
    int s = 0;
    template for (auto x : seq) {
      s += x;
    }
    return s;
  };
  struct Pair {
    int a = 20;
    int b = 22;
  };
  // i=0: 10+11+1=22; i=1: 10+11=21; i=2: 10 (break exits outer for) -> 53
  return total == 53 ? lambda(Pair{}) : 1;
}

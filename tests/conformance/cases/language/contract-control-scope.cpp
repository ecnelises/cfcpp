/* cf-test
purpose = "Resolve the scope of selection and iteration variables inside lambda predicates."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func", "basic.scope.block"]
years = [26]
mode = "run"
result = 42
*/
int main() {
  int x = 0;
  auto f = [=]() pre([] {
    if (int x = 42; x > 0)
      return x;
    else if (!x)
      return x + 1;
    return 0;
  }() == 42) pre([] {
    switch (int x = 42; x) {
    case 42: return x;
    default: return 0;
    }
  }() == 42) {
    return 42;
  };
  auto g = [=]() pre([] {
    while (int x = 42)
      return x;
    return 0;
  }() == 42) pre([] {
    for (int x = 0; x < 1; ++x)
      return x + 42;
    return 0;
  }() == 42) { return 42; };
  return f() == 42 ? g() : 1;
}

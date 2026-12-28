/* cf-test
purpose = "Retain real references after a selection, before a later declarator and in a range initializer."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "dcl.contract.func", "basic.scope.pdecl", "stmt.ranged"]
years = [26]
mode = "run"
result = 42
*/
int main() {
  int x = 42;
  auto f = [=]() pre(x == 42) {
    if (int x = 0; x)
      return 1;
    else if (x < 0)
      return 2;
    return x;
  };
  auto g = [=]() pre(x == 42) {
    int rows[][1] = {{42}};
    for (int x : rows[x - 42])
      return x;
    return 0;
  };
  auto h = [=]() pre(x == 42) {
    int first = x, x = first;
    return x;
  };
  return f() == 42 && g() == 42 ? h() : 3;
}

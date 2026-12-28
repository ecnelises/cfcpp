/* cf-test
purpose = "A subsequent structured binding cannot justify a capture needed solely by an assertion statement."
clauses = ["expr.prim.lambda", "expr.prim.lambda.capture", "stmt.contract.assert", "dcl.struct.bind"]
years = [26]
mode = "diagnose"
code = "E.contract.capture"
*/
int main() {
  int x = 42;
  auto f = [=] {
    contract_assert(x == 42); // cf-fail
    int items[] = {40, 2};
    auto [x, y] = items;
    return x + y;
  };
  return f();
}

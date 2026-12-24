/* cf-test
purpose = "A lambda cannot reflect a local introduced outside its scope"
clauses = ["expr.reflect", "expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.reflect.capture"
years = [26]
*/
int main() {
  int x = 42;
  auto l = [&]() {
    return [:^^x:]; // cf-fail
  };
  return l();
}

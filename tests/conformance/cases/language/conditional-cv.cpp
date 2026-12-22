/* cf-test
purpose = "Qualifying a conditional glvalue preserves the address of the chosen object"
clauses = ["expr.cond","dcl.type.decltype"]
mode = "run"
result = 42
*/
int main() {
  int i = 42;
  const int j = 7;
  const int &answer = true ? i : j;
  return &answer == &i ? answer : 0;
}

/* cf-test
purpose = "A constant pointer can address a local variable in the same function"
clauses = ["expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int x = 0;
  constexpr int *ptr = &x;
  *ptr = 42;
  return x;
}

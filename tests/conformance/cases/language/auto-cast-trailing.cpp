/* cf-test
purpose = "Accept the trailing comma in a braced auto conversion."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
int main() {
  int i = 41;
  int v = auto{
      i++,
  };
  return v + i - 41;
}

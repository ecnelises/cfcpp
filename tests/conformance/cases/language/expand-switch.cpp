/* cf-test
purpose = "Keep case labels of an inner switch inside their instantiation"
clauses = ["stmt.expand", "stmt.label"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int n = 0;
  template for (int x : {1, 2}) {
    switch (x) {
    case 1:
      n += 19;
      break;
    default:
      n += 23;
    }
  }
  return n;
}

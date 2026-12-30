/* cf-test
purpose = "Start a new lifetime on each dispatch inside a loop."
clauses = ["stmt.switch", "stmt.while"]
mode = "run"
result = 42
*/
int trace;
int main() {
  int n = 0;
  while (n < 2) {
    switch (n) {
    case 3:
      int x;
      break;
    default:
      x = n++ ? 2 : 4;
      trace = trace * 10 + x;
      break;
    }
  }
  return trace;
}

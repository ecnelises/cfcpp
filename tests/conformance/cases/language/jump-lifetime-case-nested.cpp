/* cf-test
purpose = "Use the nearest switch for each of two intervening declarations."
clauses = ["stmt.switch", "stmt.label"]
mode = "run"
result = 42
*/
int main() {
  int n = 0;
  switch (2) {
  case 0:
    int i;
    break;
  case 2:
    switch (1) {
    case 0:
      int j;
      break;
    case 1:
      i = 40;
      j = 2;
      n = i + j;
    }
  }
  return n;
}

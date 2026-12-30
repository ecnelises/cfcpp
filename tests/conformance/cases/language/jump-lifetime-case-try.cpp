/* cf-test
purpose = "Dispatch within a try block without entering it."
clauses = ["stmt.switch", "except.pre"]
mode = "run"
result = 42
*/
void write(int &v) { v = 42; }
int main() {
  try {
    switch (1) {
    case 0:
      int x;
      break;
    case 1:
      write(x);
      return x;
    }
  } catch (...) {
    return 1;
  }
  return 0;
}

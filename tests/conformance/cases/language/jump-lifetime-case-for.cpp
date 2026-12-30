/* cf-test
purpose = "Dispatch across a for initializer with a trivial declaration."
clauses = ["stmt.switch", "stmt.for"]
mode = "run"
result = 42
*/
void write(int &v) { v = 42; }
int main() {
  switch (1) {
    for (int i;;) {
    case 1:
      write(i);
      return i;
    }
  }
  return 0;
}

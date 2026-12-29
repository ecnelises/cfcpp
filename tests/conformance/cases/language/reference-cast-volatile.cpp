/* cf-test
purpose = "Preserve volatile access through the corresponding unsigned type."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
int main() {
  volatile int x = 40;
  volatile unsigned &r = (volatile unsigned &)x;
  r = 42;
  return x;
}

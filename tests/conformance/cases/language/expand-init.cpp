/* cf-test
purpose = "Share the init-statement and modify the original array elements"
clauses = ["stmt.expand", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
int main() {
  int xs[] = {10, 11, 12};
  template for (int i = 1; auto &n : xs) { n += i++; }
  return xs[0] + xs[1] + xs[2] + 3;
}

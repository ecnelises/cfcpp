/* cf-test
purpose = "Introduce an unnamed enum before the range declaration."
clauses = ["stmt.pre", "stmt.ranged"]
mode = "run"
result = 42
*/
int main() {
  int n[] = {40};
  for (enum : unsigned{A = 2}; int i : n)
    return i + A;
  return 0;
}

/* cf-test
purpose = "Introduce a named enum variable before the range declaration."
clauses = ["stmt.pre", "stmt.ranged"]
mode = "run"
result = 42
*/
int main() {
  int n[] = {40};
  for (enum K : unsigned{A = 2} k = A; int i : n)
    return i + k;
  return 0;
}

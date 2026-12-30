/* cf-test
purpose = "Define an unnamed enum in a for initializer."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
int main() {
  for (enum : unsigned{A = 42} v = A; v == A;)
    return v;
  return 0;
}

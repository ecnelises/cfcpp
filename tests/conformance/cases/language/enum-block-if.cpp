/* cf-test
purpose = "Declare an enum object before testing it in an if statement."
clauses = ["stmt.pre", "stmt.if"]
mode = "run"
result = 42
*/
int main() {
  if (enum : unsigned{A = 42} k = A; k == A)
    return A;
  return 1;
}

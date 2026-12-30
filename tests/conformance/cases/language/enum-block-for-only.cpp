/* cf-test
purpose = "Declare just enumerators in an init-statement."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
int main() {
  for (enum : unsigned{A = 42};;)
    return A;
}

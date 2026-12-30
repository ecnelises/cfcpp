/* cf-test
purpose = "Declare a condition variable using the enumerator from the init-statement."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
int main() {
  for (enum : unsigned char{A = 42}; int i = A;)
    return i;
  return 1;
}

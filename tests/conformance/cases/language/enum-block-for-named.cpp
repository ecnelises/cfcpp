/* cf-test
purpose = "Define a named enumeration in a for initializer."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
int main() {
  for (enum Key : unsigned{answer = 42} k = answer;;)
    return k;
}

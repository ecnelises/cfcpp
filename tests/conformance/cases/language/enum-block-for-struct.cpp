/* cf-test
purpose = "Ignore a field semicolon while locating the init-statement separator."
clauses = ["stmt.pre", "stmt.for"]
mode = "run"
result = 42
*/
int main() {
  for (struct A { int n; } a{42};;)
    return a.n;
}

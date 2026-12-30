/* cf-test
purpose = "The bound must be known at the loop even if a definition follows."
clauses = ["stmt.ranged", "dcl.array"]
mode = "diagnose"
code = "E.type.incomplete"
*/
extern int a[];
void f() {
  for (auto &x : a) // cf-fail
    x++;
}
int main() { return 42; }
int a[2];

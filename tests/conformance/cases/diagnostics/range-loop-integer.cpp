/* cf-test
purpose = "A fundamental type has no associated namespace for endpoint lookup."
clauses = ["stmt.ranged", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.overload.none"
*/
int *begin(int);
int *end(int);
int read(int x) {
  int s = 0;
  for (int x : x) // cf-fail
    s += x;
  return s;
}
int main() { return read(1); }

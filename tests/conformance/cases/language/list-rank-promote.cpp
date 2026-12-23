/* cf-test
purpose = "An integral promotion outranks conversion for a list element"
clauses = ["over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(int x) { return x; }
int f(long) { return 0; }
int main() {
  short n = 42;
  return f({n});
}

/* cf-test
purpose = "Carry the successor past a compound statement and an if branch"
clauses = ["dcl.attr.fallthrough"]
mode = "run"
result = 42
*/
int f(int n) {
  switch (n) {
  case 1: {
    if (n) {
      ++n;
      [[fallthrough]];
    } else
      return 0;
  }
  case 2:
    n += 19;
    [[fallthrough]];
  default: return n * 2;
  }
}
int main() { return f(1); }

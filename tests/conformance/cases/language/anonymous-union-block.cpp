/* cf-test
purpose = "Inject block-scope members that share storage and can change active types."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
int main() {
  union {
    int a;
    const char *p;
  };
  a = 41;
  int n = a;
  p = "x";
  return n + (p[0] == 'x');
}

/* cf-test
purpose = "Take the address of an injected block-scope name."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
int main() {
  union {
    int a;
    int b;
  };
  a = 1;
  int *p = &a;
  *p += 41;
  return a;
}

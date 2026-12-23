/* cf-test
purpose = "Inject a bit-field without losing its width or offset."
clauses = ["class.union.anon","class.bit"]
mode = "run"
result = 42
*/
int main() {
  union {
    unsigned a : 6;
    int b;
  };
  a = 42;
  return a;
}

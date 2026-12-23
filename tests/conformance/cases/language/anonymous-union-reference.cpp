/* cf-test
purpose = "Access a live injected member through a local reference."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
struct S {
  union {
    int a;
    int b;
  };
};
int main() {
  S v;
  v.b = 2;
  int &r = v.b;
  r += 40;
  return v.b;
}

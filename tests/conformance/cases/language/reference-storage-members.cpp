/* cf-test
purpose = "Keep two defaulted member initializers in different nested aggregates distinct."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int n;
struct R {
  const int &x = ++n + 0;
};
struct S {
  R a, b;
};
S s{{}, {}};
int main() {
  if (n != 2 || s.a.x != 1 || s.b.x != 2)
    return 1;
  return s.a.x + s.b.x + 39;
}

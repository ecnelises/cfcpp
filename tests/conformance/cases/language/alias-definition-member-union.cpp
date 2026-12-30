/* cf-test
purpose = "Keep union fields inside a named data member."
clauses = ["class.union.anon", "class.union"]
mode = "run"
result = 42
*/
struct C {
  using A = union {
    int x;
    long y;
  };
  A v;
};
int main() {
  C c{{42}};
  return c.v.x;
}

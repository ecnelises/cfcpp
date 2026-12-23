/* cf-test
purpose = "Preserve the identical storage address across types."
clauses = ["class.union.anon"]
mode = "run"
result = 42
*/
struct S {
  union {
    int x;
    long y;
  };
};
int main() {
  S v;
  v.x = 42;
  return static_cast<void *>(&v.x) == static_cast<void *>(&v.y) ? v.x : 1;
}

/* cf-test
purpose = "Bind a self pointer to the correct member for each array element"
clauses = ["class.base.init","expr.prim.this"]
mode = "run"
result = 42
hosted = false
*/
struct S {
  int n;
  int *p = &n;
};
int main() {
  S a[] = {{40}, {2}};
  return a[0].p == &a[0].n && a[1].p == &a[1].n ? *a[0].p + *a[1].p : 0;
}

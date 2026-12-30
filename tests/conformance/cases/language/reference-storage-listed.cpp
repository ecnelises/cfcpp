/* cf-test
purpose = "Retain distinct scalar objects for explicitly listed empty aggregates."
clauses = ["class.temporary", "dcl.init.aggr"]
mode = "run"
result = 42
*/
struct R {
  const int &n = 42;
};
R a[2] = {{}, {}};
int main() {
  if (&a[0].n == &a[1].n)
    return 1;
  return a[0].n;
}

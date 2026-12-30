/* cf-test
purpose = "Leave a default lvalue binding pointed at the original variable."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int value = 41;
struct R {
  const int &n = value;
};
R a[5]{};
int main() {
  ++value;
  if (&a[4].n != &value || &a[0].n != &a[1].n)
    return 1;
  return a[4].n;
}

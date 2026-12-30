/* cf-test
purpose = "Preserve an increment expression's lvalue result through repeated member defaults."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int k;
struct R {
  const int &n = ++k;
};
R a[2] = {{}, {}};
int main() {
  if (k != 2 || &a[0].n != &k || &a[0].n != &a[1].n)
    return 1;
  return a[1].n + 40;
}

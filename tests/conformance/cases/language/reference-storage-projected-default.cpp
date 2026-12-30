/* cf-test
purpose = "Retain two different complete objects behind a shared member projection."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int k;
struct D {
  int x;
};
struct R {
  const int &n = D{++k}.x;
};
R a[] = {{}, {}};
int main() {
  if (a[0].n != 1 || a[1].n != 2 || &a[0].n == &a[1].n)
    return 1;
  return 40 + k;
}

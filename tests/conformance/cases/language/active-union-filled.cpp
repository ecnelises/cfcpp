/* cf-test
purpose = "Writing one active element leaves all initialized siblings alive."
clauses = ["class.union","basic.memobj"]
mode = "run"
result = 42
*/
union X {
  int i;
  int a[4];
};
int main() {
  X x{.a = {}};
  x.a[2] = 42;
  return x.a[0] + x.a[2] + x.a[3];
}

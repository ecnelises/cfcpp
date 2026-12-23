/* cf-test
purpose = "Keep the union member identity on a pointer to an individual array element"
clauses = ["class.union","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.union"
*/
union W {
  int a[2];
  long n;
};
int main() {
  W x{{2, 42}};
  int *p = &x.a[1];
  x.n = 0;
  return *p; // cf-fail
}

/* cf-test
purpose = "Copy an array member and its active status with a trivial union assignment"
clauses = ["class.union","basic.life","class.copy.assign"]
mode = "run"
result = 42
hosted = false
*/
union W {
  int a[2];
  long n;
};
int main() {
  W x{{2, 42}};
  W y{.n = 0};
  y = x;
  return y.a[1];
}

/* cf-test
purpose = "Assignment through built-in array subscripting begins the array lifetime"
clauses = ["class.union","basic.life","expr.sub"]
mode = "run"
result = 42
hosted = false
*/
union X {
  int j;
  int a[4];
};
int main() {
  X x{.j = 0};
  x.a[2] = 42;
  return x.a[2];
}

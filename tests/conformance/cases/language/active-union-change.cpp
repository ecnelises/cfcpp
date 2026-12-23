/* cf-test
purpose = "Read the previous value before switching union members in an assignment"
clauses = ["class.union","basic.life"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
int main() {
  U u{40};
  u.b = u.a + 2;
  return u.b;
}

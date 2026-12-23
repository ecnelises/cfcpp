/* cf-test
purpose = "Read the first variant member after aggregate initialization"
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
  U u{42};
  return u.a;
}

/* cf-test
purpose = "Form a pointer to an inactive member without reading it"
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
  U u{.b = 42};
  int *p = &u.a;
  return p ? u.b : 0;
}

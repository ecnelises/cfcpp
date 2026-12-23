/* cf-test
purpose = "A trivial union assignment starts the source member at the destination"
clauses = ["class.union","basic.life","class.copy.assign"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
int main() {
  U a{0}, b{.b = 42};
  a = b;
  return a.b;
}

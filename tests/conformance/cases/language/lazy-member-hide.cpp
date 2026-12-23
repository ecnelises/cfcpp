/* cf-test
purpose = "A derived conversion hides only the same conversion type"
clauses = ["class.conv.fct"]
mode = "run"
result = 42
*/
struct B {
  operator int() const { return 1; }
  operator short() const { return 2; }
};
struct D : B {
  operator int() const { return 40; }
};
int main() {
  D d{};
  int i = d;
  short j = d;
  return i + j;
}

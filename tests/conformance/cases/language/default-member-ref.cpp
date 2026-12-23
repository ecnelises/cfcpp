/* cf-test
purpose = "Bind a reference to another member of this object"
clauses = ["class.mem","dcl.init.ref"]
mode = "run"
result = 42
hosted = false
*/
struct S {
  int x = 40;
  int &r = x;
};
int main() {
  S s{};
  s.r += 2;
  return s.x;
}

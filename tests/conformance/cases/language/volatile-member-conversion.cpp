/* cf-test
purpose = "Select a volatile conversion operator for a volatile source"
clauses = ["class.mfct","dcl.type.cv","class.conv.fct"]
mode = "run"
result = 42
*/
struct S {
  int x;
  operator int() volatile { return x; }
};
int main() {
  volatile S s{42};
  return s;
}

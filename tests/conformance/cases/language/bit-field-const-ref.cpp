/* cf-test
purpose = "A const lvalue reference binds a temporary copy of the field."
clauses = ["class.bit","dcl.init.ref"]
mode = "run"
result = 42
*/
struct S {
  unsigned x : 6;
};
int main() {
  S s{42};
  const unsigned &r = s.x;
  s.x = 2;
  return r;
}

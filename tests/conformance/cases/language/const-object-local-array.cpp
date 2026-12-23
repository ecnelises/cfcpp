/* cf-test
purpose = "The elements of a mutable array member can change in an automatic const object."
clauses = ["dcl.stc","dcl.type.cv"]
mode = "run"
result = 42
*/
struct C {
  mutable int x[2];
};
int main() {
  const C m{};
  m.x[1] = 42;
  return m.x[1];
}

/* cf-test
purpose = "All elements of a mutable array member are writable through a const object."
clauses = ["dcl.stc","dcl.type.cv"]
mode = "run"
result = 42
*/
struct A {
  mutable int data[2];
};
const A a{{0, 42}};
int main() {
  a.data[0] = 41;
  ++a.data[0];
  return a.data[0];
}

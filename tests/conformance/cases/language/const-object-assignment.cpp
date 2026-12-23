/* cf-test
purpose = "Replace the value of a mutable class subobject through a const instance."
clauses = ["dcl.stc","class.copy.assign"]
mode = "run"
result = 42
*/
struct Item {
  int n;
};
struct A {
  mutable Item value;
};
int main() {
  const A a{};
  a.value = Item{42};
  return a.value.n;
}

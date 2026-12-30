/* cf-test
purpose = "Define a named member class in an alias and use both names."
clauses = ["dcl.typedef", "class.nest"]
mode = "run"
result = 42
*/
struct C {
  using A = struct B {
    int x;
  };
};
int main() {
  C::B b{42};
  C::A a = b;
  return a.x;
}

/* cf-test
purpose = "Retain the base subobject of a single derived class lvalue"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "run"
result = 42
*/
struct A {
  int i;
};
struct B : A {};
int main() {
  B b{{40}};
  A &a{b};
  a.i += 2;
  return b.i;
}

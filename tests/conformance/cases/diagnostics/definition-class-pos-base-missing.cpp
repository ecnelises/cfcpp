/* cf-test
purpose = "Diagnose an undeclared call inside initialization through a base alias."
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct B {
  using I = int;
};
template<class T> struct A : B {
  int f() {
    I item(missing(42)); // cf-fail
    return item;
  }
};
int main() { return 42; }

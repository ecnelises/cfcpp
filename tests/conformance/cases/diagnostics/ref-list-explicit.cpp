/* cf-test
purpose = "Exclude explicit constructors in copy-list initialization of a temporary"
clauses = ["dcl.init.list","dcl.init.ref"]
mode = "diagnose"
code = "E.init.explicit"
*/
struct A {};
struct B {
  explicit B(const A &) {}
};
int main() {
  A a;
  const B &b{a}; // cf-fail
}

/* cf-test
purpose = "A base class without a const-default-constructible subobject prevents const default-initialization"
clauses = ["dcl.init"]
mode = "diagnose"
code = "E.init.const"
*/
struct B {
  int n;
};
struct X : B {
  int i = 2;
};
int main() {
  const X x; // cf-fail
}

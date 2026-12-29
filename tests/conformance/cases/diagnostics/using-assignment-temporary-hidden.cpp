/* cf-test
purpose = "A derived class hides base move assignment by default."
clauses = ["class.copy.assign"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct B {
  int n;
};
struct D : B {
  int x;
};
int main() {
  D d{{0}, 22};
  d.operator=(B{20}); // cf-fail
  return d.n + d.x;
}

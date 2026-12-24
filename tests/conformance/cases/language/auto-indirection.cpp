/* cf-test
purpose = "Deduce the element type behind two levels of indirection."
clauses = ["dcl.type.auto.deduct", "dcl.ptr"]
mode = "run"
result = 42
*/
struct S {
  int v;
};
int main() {
  S s{42};
  S *p = &s;
  auto **r = &p;
  return (*r)->v;
}

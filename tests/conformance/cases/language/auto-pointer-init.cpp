/* cf-test
purpose = "Direct initialization accepts both parentheses and braces around a pointer."
clauses = ["dcl.type.auto.deduct", "dcl.ptr"]
mode = "run"
result = 42
*/
int main() {
  int a[] = {42};
  auto *p(a);
  auto **q{&p};
  auto *const *r(q);
  return **r;
}

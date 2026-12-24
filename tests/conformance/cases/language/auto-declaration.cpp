/* cf-test
purpose = "The same placeholder can occur in distinct declarators."
clauses = ["dcl.type.auto.deduct", "dcl.spec.auto"]
mode = "run"
result = 42
*/
int main() {
  int value = 40;
  auto a = value, *b = &value, **c = &b, &r = value;
  ++**c;
  ++r;
  return a == 40 ? value : 0;
}

/* cf-test
purpose = "A later parameter may use the size of a parameter whose type is still being deduced."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.deduct.call", "basic.scope.param"]
mode = "run"
result = 42
*/
int read(auto &value, int (&items)[sizeof(value)]) { return items[0]; }
int main() {
  int value = 0;
  int items[sizeof(value)] = {42};
  return read(value, items);
}

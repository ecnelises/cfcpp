/* cf-test
purpose = "A nullptr_t argument does not make a bool parameter viable even against an ellipsis."
clauses = ["over.best.ics", "conv.bool", "dcl.init"]
mode = "run"
result = 42
*/
int take(bool) { return 1; }
int take(...) { return 21; }
int main() {
  decltype(nullptr) n;
  return take(nullptr) + take(n);
}

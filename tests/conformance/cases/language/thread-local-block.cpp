/* cf-test
purpose = "A block variable with thread storage is initialized once on entry."
clauses = ["basic.stc.thread", "stmt.dcl", "dcl.stc"]
mode = "run"
result = 42
hosted = true
*/
int calls;
int start(int n) {
  ++calls;
  return n;
}
int *count(int n) {
  thread_local int i = start(n);
  static thread_local int k = 0;
  i += ++k;
  return &i;
}
int main() {
  if (calls)
    return 1;
  auto p = count(39);
  auto q = count(12);
  return calls == 1 && p == q ? *p : 2;
}

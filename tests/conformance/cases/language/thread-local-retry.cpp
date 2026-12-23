/* cf-test
purpose = "A throwing block initializer is retried only until the first successful initialization."
clauses = ["basic.stc.thread", "stmt.dcl", "except.throw"]
mode = "run"
result = 42
hosted = true
*/
int calls;
int create() {
  if (!calls++)
    throw 2;
  return 20;
}
int f() {
  thread_local int n = create();
  return n++;
}
int main() {
  try {
    f();
    return 1;
  } catch (int n) {
    if (n != 2)
      return 2;
  }
  int a = f();
  int b = f();
  return calls == 2 ? a + b + 1 : 3;
}

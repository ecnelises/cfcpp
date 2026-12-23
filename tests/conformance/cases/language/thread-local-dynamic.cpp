/* cf-test
purpose = "The first access observes the ordered dynamic initializers in the defining unit."
clauses = ["basic.stc.thread", "basic.start.dynamic"]
mode = "run"
result = 42
hosted = true
*/
int calls;
int init(int n) {
  ++calls;
  return n + 1;
}
thread_local int first = init(19);
thread_local int second = init(first);
thread_local int *cursor = &second;
int main() {
  if (*cursor != 21 || calls != 2 || cursor != &second)
    return 1;
  return ++*cursor + first;
}

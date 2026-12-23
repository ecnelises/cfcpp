/* cf-test
purpose = "An external thread object and an inline function local have matching identities across units."
clauses = ["basic.stc.thread", "basic.start.dynamic", "dcl.inline"]
mode = "run"
result = 42
hosted = true
units = ["units/thread-local.cc"]
*/
extern int calls;
extern thread_local int n;
int *get();
int *peer();
inline int *other() {
  thread_local int k = 25;
  return &k;
}
int main() {
  if (n != 17 || calls != 1 || &n != get() || peer() != other())
    return 1;
  return n + *other();
}

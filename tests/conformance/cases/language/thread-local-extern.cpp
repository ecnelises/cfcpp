/* cf-test
purpose = "A block extern declaration refers to the thread object in its namespace."
clauses = ["basic.stc.thread", "dcl.stc"]
mode = "run"
result = 42
hosted = true
*/
namespace N {
int *get() {
  extern thread_local int x;
  return &x;
}
thread_local int x = 41;
} // namespace N
int main() {
  auto p = N::get();
  return p == &N::x ? ++*p : 1;
}

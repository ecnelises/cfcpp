/* cf-test
purpose = "A structured binding projects subobjects of one thread-local holding variable."
clauses = ["basic.stc.thread", "dcl.struct.bind", "stmt.dcl"]
mode = "run"
result = 42
hosted = true
*/
struct Pair {
  int x;
  int y;
};
int f(int i) {
  thread_local auto [x, y] = Pair{i, 2};
  return x++ + y;
}
int main() {
  int a = f(18);
  return a + f(0) + 1;
}

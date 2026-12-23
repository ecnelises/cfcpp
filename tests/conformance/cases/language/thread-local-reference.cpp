/* cf-test
purpose = "Thread references bind at run time and a temporary lasts through subsequent calls."
clauses = ["basic.stc.thread", "class.temporary", "stmt.dcl"]
mode = "run"
result = 42
hosted = true
*/
thread_local int x = 5;
thread_local int &alias = x;
int n;
struct Box {
  int value;
  Box(int i) : value(i) { ++n; }
  ~Box() { --n; }
};
int value(int i) {
  thread_local const Box &b = Box(i);
  return b.value;
}
int main() {
  if (n || value(18) != 18 || value(2) != 18 || n != 1)
    return 1;
  ++alias;
  return value(12) + value(12) + x;
}

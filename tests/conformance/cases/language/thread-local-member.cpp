/* cf-test
purpose = "Inline and out-of-class thread members have one address per thread."
clauses = ["basic.stc.thread", "class.static.data", "dcl.stc"]
mode = "run"
result = 42
hosted = true
*/
struct S {
  static thread_local int x;
  inline thread_local static int y = 12;
  int value() { return x + y; }
};
thread_local int S::x = 7;
int main() {
  S a, b;
  a.x = 5;
  b.y += 4;
  return &a.x == &b.x && &b.y == &S::y ? a.value() + b.value() : 1;
}

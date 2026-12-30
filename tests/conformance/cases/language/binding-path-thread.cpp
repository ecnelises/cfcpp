/* cf-test
purpose = "Keep the selected namespace thread-local owner's noninitial member."
clauses = ["basic.stc.thread", "class.temporary"]
mode = "run"
result = 42
*/
int live;
struct A {
  int a, b;
  A(int v) : a(v), b(v + 1) { live += 1; }
  ~A() { live -= 1; }
};
bool flag() { return false; }
thread_local const int &result = flag() ? A(9).a : A(41).b;
int main() {
  int v = result;
  if (live != 1)
    return 1;
  return v;
}

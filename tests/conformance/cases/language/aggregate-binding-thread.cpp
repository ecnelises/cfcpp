/* cf-test
purpose = "Retain a reference element in thread storage."
clauses = ["class.temporary", "basic.stc.thread"]
mode = "run"
result = 42
*/
int live;
struct D {
  int v;
  D(int x) : v(x) { ++live; }
  ~D() { --live; }
};
struct Q {
  const D &d;
};
thread_local Q q{D(42)};
int main() {
  int n = q.d.v;
  return live == 1 ? n : 1;
}

/* cf-test
purpose = "Provide separate backing objects for implicit thread-local array elements."
clauses = ["class.temporary", "basic.stc.thread"]
mode = "run"
result = 42
*/
int live, next;
struct D {
  int n;
  D() : n(++next) { ++live; }
  ~D() { --live; }
};
struct R {
  const D &d = D{};
};
thread_local R a[3]{};
int main() {
  int n = a[2].d.n;
  if (live != 3 || &a[0].d == &a[1].d)
    return 1;
  return n + 39;
}

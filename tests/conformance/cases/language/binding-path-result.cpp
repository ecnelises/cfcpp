/* cf-test
purpose = "Project through a returned noncopyable class prvalue."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int live;
struct A {
  int a, b;
  A(int v) : a(v), b(v + 1) { ++live; }
  A(const A &) = delete;
  ~A() { --live; }
};
A make(int v) { return A(v); }
bool flag() { return false; }
const int &r = flag() ? make(0).a : make(41).b;
int main() {
  if (live != 1)
    return 4;
  return r;
}

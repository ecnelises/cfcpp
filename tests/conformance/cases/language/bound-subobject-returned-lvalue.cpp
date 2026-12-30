/* cf-test
purpose = "Keep the original object for a function returning an lvalue reference."
clauses = ["class.temporary"]
mode = "run"
result = 42
*/
int destroyed = 0;
struct X {
  int pad;
  int n;
  ~X() { ++destroyed; }
};
X x{1, 40};
X &get() { return x; }
const int &n = get().n;
int main() {
  x.n += 2;
  return &n == &x.n ? n : 1;
}

/* cf-test
purpose = "Change from a scalar to elements of an anonymous array in constexpr execution."
clauses = ["class.union.anon","class.union","expr.const"]
mode = "run"
result = 42
*/
struct S {
  int tag;
  union {
    int i;
    int arr[2];
  };
  int tail;
};
constexpr int run() {
  S x;
  x.tag = 1;
  x.i = 41;
  int y = x.i;
  x.arr[0] = y;
  x.arr[1] = 1;
  return x.arr[0] + x.arr[1];
}
static_assert(run() == 42);
int main() { return run(); }

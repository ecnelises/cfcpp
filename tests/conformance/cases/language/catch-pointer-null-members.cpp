/* cf-test
purpose = "Convert nullptr_t to the target data and function member null representations."
clauses = ["except.handle", "conv.mem"]
mode = "run"
result = 42
*/
struct B {
  int m;
  int f(int) const;
};
int main() {
  int n = 0;
  try {
    throw nullptr;
  } catch (int B::*p) {
    if (!p && p != &B::m)
      n += 20;
  }
  try {
    throw nullptr;
  } catch (int (B::*p)(int) const) {
    if (!p)
      n += 22;
  }
  return n;
}

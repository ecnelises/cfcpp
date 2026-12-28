/* cf-test
purpose = "A function pointer may lose noexcept in a handler and cannot become an object pointer."
clauses = ["except.handle", "conv.fctptr", "conv.ptr"]
mode = "run"
result = 42
*/
int f(int n) noexcept { return n + 2; }
int g(int n) { return n; }
int main() {
  int n = 0;
  try {
    throw &g;
  } catch (int (*)(int) noexcept) {
    return 1;
  } catch (int (*p)(int)) {
    n = p(40);
  }
  try {
    throw &f;
  } catch (void *) {
    return 2;
  } catch (int (*p)(int)) {
    return p(n);
  } catch (...) {
    return 3;
  }
  return 4;
}

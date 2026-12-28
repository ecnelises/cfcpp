/* cf-test
purpose = "A direct function pointer conversion does not allow a nested function pointer to lose noexcept."
clauses = ["except.handle", "conv.qual", "conv.fctptr"]
mode = "run"
result = 42
*/
int get() noexcept { return 42; }
int main() {
  auto p = &get;
  try {
    throw &p;
  } catch (int (**)()) {
    return 1;
  } catch (int (*const *v)() noexcept) {
    return (**v)();
  } catch (...) {
    return 2;
  }
}

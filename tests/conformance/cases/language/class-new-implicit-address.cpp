/* cf-test
purpose = "Resolve an overloaded function address without exposing library type names."
clauses = ["basic.stc.dynamic","new.delete.single"]
mode = "run"
result = 42
hosted = true
*/
int main() {
  using A = void *(*)(decltype(sizeof(0)));
  using D = void (*)(void *) noexcept;
  A a = &::operator new;
  D d = &::operator delete;
  auto p = a(4);
  int n = p ? 42 : 1;
  d(p);
  return n;
}

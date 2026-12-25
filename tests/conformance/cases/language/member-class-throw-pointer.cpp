/* cf-test
purpose = "A throw of a pointer requires the complete element even when the pointer value is null."
clauses = ["temp.inst", "except.throw"]
mode = "run"
result = 42
hosted = true
*/
template<class T> struct Box {
  struct Item { int value = 42; };
};
using R = Box<int>::Item;
int main() {
  R *p = nullptr;
  try { throw p; }
  catch (R *q) { return q ? 0 : 42; }
}

/* cf-test
purpose = "Throwing a reference result needs the complete nested class for the exception object."
clauses = ["temp.inst", "except.throw"]
mode = "run"
result = 42
hosted = true
*/
template<class T> struct Box {
  struct Item { int value = 42; };
};
using R = Box<int>::Item;
R &get();
int main() {
  try { throw get(); }
  catch (const R &r) { return r.value; }
}
R &get() {
  static R r;
  return r;
}

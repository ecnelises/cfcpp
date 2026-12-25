/* cf-test
purpose = "A handler using a pointer alias requires completion of only the pointed-to class."
clauses = ["temp.inst", "except.handle"]
mode = "run"
result = 42
hosted = true
*/
template<class T> struct Box {
  struct Item { int value = 42; };
};
using R = Box<int>::Item;
using Pointer = R *;
int main() {
  try { throw 42; }
  catch (Pointer) { return 0; }
  catch (int n) { return n; }
}

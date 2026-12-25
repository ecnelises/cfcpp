/* cf-test
purpose = "Throwing a double pointer does not require completing its ultimate pointee."
clauses = ["temp.inst", "except.handle", "except.throw"]
mode = "run"
result = 42
hosted = true
*/
template<class T> struct Box {
  struct Item { typename T::missing value; };
};
using Pointer = Box<int>::Item **;
int main() {
  Pointer p = nullptr;
  try { throw p; }
  catch (Pointer q) { return q ? 0 : 42; }
}

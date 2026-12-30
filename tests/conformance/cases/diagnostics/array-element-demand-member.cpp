/* cf-test
purpose = "Instantiate the class when laying out an array member."
clauses = ["temp.inst", "class.mem"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4); // cf-fail
  T data;
};
struct C {
  Box<int> a[3];
};
int main() { return 42; }

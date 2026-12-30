/* cf-test
purpose = "Instantiate the class when defining an array through its alias."
clauses = ["temp.inst", "basic.def"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4); // cf-fail
  T data;
};
using A = Box<int>[3];
A a;
int main() { return 42; }

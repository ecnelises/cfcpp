/* cf-test
purpose = "Do not use a same-named dependent member for a global alias."
clauses = ["temp.alias"]
mode = "run"
result = 42
*/
using V = void;
template<class T> struct A {
  using V = T;
  int f(::V) { return 42; }
};
int main() { return A<void>{}.f(); }

/* cf-test
purpose = "A static member can declare an object of an uninstantiated type."
clauses = ["temp.inst","class.static.data"]
mode = "run"
result = 42
*/
template <class T> struct A {
  static_assert(sizeof(T) > 8);
};
struct B {
  static A<int> value;
};
int main() { return 42; }

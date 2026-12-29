/* cf-test
purpose = "An intervening forward declaration and a renamed definition preserve the same friend."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
class A {
  template<class> friend struct F;
  int x = 42;
};
template<class T> struct F;
template<class U> struct F {
  int f() { return A{}.x; }
};
int main() { return F<char>{}.f(); }

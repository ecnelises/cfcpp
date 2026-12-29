/* cf-test
purpose = "A first namespace definition after the grant acquires access to the granting class."
clauses = ["temp.friend", "class.friend"]
mode = "run"
result = 42
*/
class A {
  template<class> friend struct F;
  int x = 42;
};
template<typename U> struct F {
  int f() { return A{}.x; }
};
int main() { return F<char>{}.f(); }

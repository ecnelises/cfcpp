/* cf-test
purpose = "Bind a private static constant inside the member body."
clauses = ["temp.mem", "class.access.nest"]
mode = "run"
result = 42
*/
class A {
  static constexpr int value = 42;

public:
  template<class T> struct B;
};
template<class T> struct A::B {
  static int f() { return value; }
};
int main() { return A::B<int>::f(); }

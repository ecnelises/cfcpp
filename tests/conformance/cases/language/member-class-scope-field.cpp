/* cf-test
purpose = "Refer to a private alias in a member declaration."
clauses = ["temp.mem", "class.access.nest"]
mode = "run"
result = 42
*/
class A {
  using N = int;

public:
  template<class T> struct B;
};
template<class T> struct A::B {
  N n;
};
int main() { return A::B<int>{42}.n; }

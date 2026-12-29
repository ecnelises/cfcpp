/* cf-test
purpose = "Check private access with a substituted enclosing class."
clauses = ["class.access.nest"]
mode = "run"
result = 42
*/
template<class T> struct A {
private:
  T n;

public:
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A<int>::B;
  return X{42}.x;
}

/* cf-test
purpose = "Retain a member template default declared inside the class."
clauses = ["class.static.data", "temp.param"]
mode = "run"
result = 42
*/
struct X {
  template<class T = int> static T v;
};
template<class U> U X::v = 42;
int main() { return X::v<>; }

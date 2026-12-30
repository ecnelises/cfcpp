/* cf-test
purpose = "Check the destructor of the selected class specialization."
clauses = ["dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
template<class T> struct A {
  T n = 42;
  ~A() {}
};
constexpr A<int> v{}; // cf-fail
int main() { return 42; }

/* cf-test
purpose = "Recognize a constexpr destructor after class template substitution."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
template<class T> struct A {
  T n = 42;
  constexpr ~A() {}
};
constexpr A<int> v{};
int main() { return v.n; }

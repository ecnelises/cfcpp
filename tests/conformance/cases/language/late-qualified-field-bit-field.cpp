/* cf-test
purpose = "Test an unevaluated qualified bit-field in a requirement."
clauses = ["temp.dep", "class.bit"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct A {
  int x : 4;
};
int main() { return field<A> ? 42 : 0; }

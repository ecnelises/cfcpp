/* cf-test
purpose = "Enforce a private base path in unevaluated lookup."
clauses = ["temp.dep", "class.access.base"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct B {
  int x;
};
class A : B {};
int main() { return !field<A> ? 42 : 0; }

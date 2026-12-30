/* cf-test
purpose = "Find a field made public by a derived using-declaration."
clauses = ["temp.dep", "namespace.udecl"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
class B {
protected:
  int x;
};
struct A : B {
  using B::x;
};
int main() { return field<A> ? 42 : 0; }

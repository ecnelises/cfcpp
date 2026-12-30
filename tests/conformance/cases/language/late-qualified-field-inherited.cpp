/* cf-test
purpose = "Look up an inherited field when substituting a later class."
clauses = ["temp.dep", "class.member.lookup"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct B {
  int x;
};
struct A : B {};
int main() { return field<A> ? 42 : 0; }

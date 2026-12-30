/* cf-test
purpose = "Prefer a direct field over a hidden private base declaration."
clauses = ["temp.dep", "class.member.lookup"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct B {
private:
  int x;
};
struct A : B {
  int x;
};
int main() { return field<A> ? 42 : 0; }

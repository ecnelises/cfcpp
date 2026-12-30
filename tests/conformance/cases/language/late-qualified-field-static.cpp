/* cf-test
purpose = "Retain ordinary static member access in the same requirement."
clauses = ["temp.dep"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct A {
  static constexpr int x = 3;
};
int main() { return field<A> ? 42 : 0; }

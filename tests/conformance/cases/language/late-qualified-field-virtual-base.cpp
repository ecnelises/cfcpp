/* cf-test
purpose = "Use a shared field reached through a virtual diamond."
clauses = ["temp.dep", "class.mi"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct B {
  int x;
};
struct L : virtual B {};
struct R : virtual B {};
struct A : L, R {};
int main() { return field<A> ? 42 : 0; }

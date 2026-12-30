/* cf-test
purpose = "Resolve the qualifier to a class template specialization."
clauses = ["temp.dep", "temp.inst"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
template<class T> struct Box {
  T x;
};
using A = Box<int>;
int main() { return field<A> ? 42 : 0; }

/* cf-test
purpose = "Name the nested class through a type alias."
clauses = ["temp.dep", "class.nest"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct Box {
  struct A {
    int x;
  };
};
using A = Box::A;
int main() { return field<A> ? 42 : 0; }

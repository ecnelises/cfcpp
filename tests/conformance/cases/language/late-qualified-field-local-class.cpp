/* cf-test
purpose = "Use a class defined in the instantiating block."
clauses = ["temp.dep", "class.local"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
int main() {
  struct A {
    int x;
  };
  return field<A> ? 42 : 0;
}

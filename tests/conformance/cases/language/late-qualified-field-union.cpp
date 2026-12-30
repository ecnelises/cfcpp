/* cf-test
purpose = "Find an injected union field of a later class."
clauses = ["temp.dep", "class.union.anon"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct A {
  union {
    int x;
    long y;
  };
};
int main() { return field<A> ? 42 : 0; }

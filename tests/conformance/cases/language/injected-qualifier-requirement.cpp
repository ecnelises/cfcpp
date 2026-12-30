/* cf-test
purpose = "Check qualifier access in a requires-expression during substitution."
clauses = ["class.access", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T>
concept Can = requires { T::P::k; };
class A {
  struct P {
    static constexpr int k = 42;
  };
};
struct X {
  struct P {
    static constexpr int k = 42;
  };
};
int main() { return !Can<A> && Can<X> ? 42 : 0; }

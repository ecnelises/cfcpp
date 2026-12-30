/* cf-test
purpose = "Fail a requirement on a private enumerator of a class template."
clauses = ["class.access", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
template<class T> class A {
  enum E { v = 42 };
};
using X = A<char>;
template<class T>
concept C = requires { T::v; };
int main() { return !C<X> ? 42 : 0; }

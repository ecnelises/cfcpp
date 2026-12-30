/* cf-test
purpose = "Reject an ambiguous repeated base subobject in a requirement."
clauses = ["temp.dep", "class.mi"]
mode = "run"
result = 42
*/
template<class T>
concept field = requires { T::x; };
struct B {
  int x;
};
struct L : B {};
struct R : B {};
struct A : L, R {};
int main() { return !field<A> ? 42 : 0; }

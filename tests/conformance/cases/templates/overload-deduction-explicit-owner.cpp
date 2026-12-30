/* cf-test
purpose = "Check an explicit member pointer owner while deducing the signature."
clauses = ["temp.arg.explicit", "temp.deduct.type"]
mode = "run"
result = 42
*/
struct A {
  int f(int n) { return n + 1; }
  int f(char);
};
template<class U, class T> int g(T (U::*p)(T)) { return (A{}.*p)(41); }
int main() { return g<A>(&A::f); }

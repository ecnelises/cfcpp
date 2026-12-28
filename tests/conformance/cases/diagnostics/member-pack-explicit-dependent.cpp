/* cf-test
purpose = "Reject copy-initialization when the member parameter makes the condition true."
clauses = ["temp.variadic", "temp.mem", "dcl.fct.spec"]
mode = "diagnose"
code = "E.type.conversion"
*/
template<class... T> struct A {
  int n;
  template<class V> explicit(((sizeof(T) > sizeof(V)) || ...)) A(V x) : n(x) {}
};
int main() {
  A<long long, short> a = 42; // cf-fail
  return a.n;
}

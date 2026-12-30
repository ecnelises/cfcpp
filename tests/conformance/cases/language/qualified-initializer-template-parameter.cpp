/* cf-test
purpose = "Parse an explicit alias template-id as a function return type."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
struct X {
  template<class U> using Data = U;
};
template<class T> struct Y : X {};
struct B {
  int n;
  B(int i) : n(i) {}
};
B test(Y<int>::template Data<long>());
B test(Y<int>::template Data<long> (*)()) { return B{42}; }
int main() { return test(nullptr).n; }

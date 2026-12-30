/* cf-test
purpose = "Reject a capture default in a class template static member initializer."
clauses = ["expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.lambda.capture"
*/
template<class T> struct X {
  static inline int n = [&] { return 42; }(); // cf-fail
};
int main() { return X<int>::n; }

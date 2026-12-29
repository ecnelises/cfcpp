/* cf-test
purpose = "A dependent decltype that becomes void cannot introduce an empty list."
clauses = ["temp.alias", "dcl.fct"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct W {
  using F = int(decltype(T())); // cf-fail
};
W<void>::F *p;
int main() { return 42; }

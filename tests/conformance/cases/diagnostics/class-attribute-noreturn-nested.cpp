/* cf-test
purpose = "Diagnose a function attribute on a member class of an instantiated template."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
template<class T> struct O {
  class [[noreturn]] A { // cf-fail
    T n;
  };
};
O<int> o;
int main() { return 42; }

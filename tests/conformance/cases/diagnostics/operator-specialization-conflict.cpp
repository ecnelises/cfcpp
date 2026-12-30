/* cf-test
purpose = "Reject a parameter type conflicting with an explicit argument."
clauses = ["temp.expl.spec", "temp.arg.explicit"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct X {
  template<class T> int operator()(T) { return 1; }
};
template<> int X::operator()<long>(int) { return 42; } // cf-fail
int main() { return X{}(1); }

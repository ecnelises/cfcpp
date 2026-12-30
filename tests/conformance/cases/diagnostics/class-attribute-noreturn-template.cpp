/* cf-test
purpose = "Reject noreturn on a class template even without its instantiation."
clauses = ["class.pre", "dcl.attr.noreturn"]
mode = "diagnose"
code = "E.attribute.noreturn"
*/
template<class T> struct [[noreturn]] A { // cf-fail
  T n;
};
int main() { return 42; }

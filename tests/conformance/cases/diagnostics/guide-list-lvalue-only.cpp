/* cf-test
purpose = "Reject a temporary list for a nonconst reference."
clauses = ["over.match.class.deduct","over.match.list"]
mode = "diagnose"
code = "E.template.deduction"
*/
#include <initializer_list>
template <class T> struct X {
  X(std::initializer_list<T> &, int = 0) {}
};
int main() { X x{1, 2, 3}; } // cf-fail

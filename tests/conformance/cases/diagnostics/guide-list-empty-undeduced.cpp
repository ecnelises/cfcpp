/* cf-test
purpose = "Reject an empty list with no source of element type deduction."
clauses = ["over.match.class.deduct","over.match.list"]
mode = "diagnose"
code = "E.template.deduction"
*/
#include <initializer_list>
template <class T> struct X {
  X(std::initializer_list<T>) {}
};
int main() { X x{}; } // cf-fail

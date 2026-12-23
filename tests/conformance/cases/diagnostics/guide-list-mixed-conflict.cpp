/* cf-test
purpose = "Reject conflicting deductions for list elements."
clauses = ["over.match.class.deduct","over.match.list"]
mode = "diagnose"
code = "E.template.deduction"
*/
#include <initializer_list>
template <class T> struct X {
  X(std::initializer_list<T> x, int v = 1) {}
};
int main() { X x{1, 2L, 3}; } // cf-fail

/* cf-test
purpose = "Do not supply an absent required trailing argument."
clauses = ["over.match.class.deduct","over.match.list"]
mode = "diagnose"
code = "E.template.deduction"
*/
#include <initializer_list>
template <class T> struct X {
  X(std::initializer_list<T> x, int v) {}
};
int main() { X x{1, 2, 3}; } // cf-fail

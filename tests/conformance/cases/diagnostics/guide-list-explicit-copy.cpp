/* cf-test
purpose = "Reject an explicit guide selected by copy-list-initialization."
clauses = ["over.match.class.deduct","over.match.list"]
mode = "diagnose"
code = "E.init.explicit"
*/
#include <initializer_list>
template <class T> struct X {
  explicit X(std::initializer_list<T>, int = 0) {}
};
int main() { X x = {1, 2, 3}; } // cf-fail

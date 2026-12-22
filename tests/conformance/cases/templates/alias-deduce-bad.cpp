/* cf-test
purpose = "An argument with no pointer layer rejects the pointer alias candidate"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <class T> using Ptr = T *;
template <class T> int f(Ptr<T> p) { return *p; }
int f(...) { return 42; }
int main() { return f(0); }

/* cf-test
purpose = "A matching pointer cannot supply an argument used only in a qualifier."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T, int N = 2> struct Box {
  int n = 42;
};
using B = Box<int>;
template<class T> int f(Box<typename T::Item> *p) { return 42; }
int main() { return f((B *)nullptr); } // cf-fail

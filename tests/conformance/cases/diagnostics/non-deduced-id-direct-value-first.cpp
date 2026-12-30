/* cf-test
purpose = "The pointer must participate even if a later argument supplies the same constant."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T, int N = 2> struct Box {
  int n = 42;
};
using B = Box<int>;
template<int N> int f(Box<int, N> *p, Box<int, N>) { return 42; }
int main() { return f(nullptr, B{}); } // cf-fail

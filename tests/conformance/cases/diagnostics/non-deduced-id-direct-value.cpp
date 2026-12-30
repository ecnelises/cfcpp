/* cf-test
purpose = "A directly named constant parameter still requires deduction in the pointer."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T, int N = 2> struct Box {
  int n = 42;
};
using B = Box<int>;
template<int N> int f(Box<int, N>, Box<int, N> *p) { return 42; }
int main() { return f(B{}, nullptr); } // cf-fail

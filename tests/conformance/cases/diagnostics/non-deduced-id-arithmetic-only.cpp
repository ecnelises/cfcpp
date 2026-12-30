/* cf-test
purpose = "Arithmetic alone cannot deduce a constant template argument."
clauses = ["temp.deduct.type", "temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T, int N = 2> struct Box {
  int n = 42;
};
template<int N> int f(Box<int, N + 1> *p) { return 42; }
int main() { return f(nullptr); } // cf-fail

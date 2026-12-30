/* cf-test
purpose = "Reject substitution of a missing nested member."
clauses = ["temp.deduct.call", "temp.deduct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T, int N = 2> struct Box {
  int n = 42;
};
template<class T> int f(T, Box<typename T::Item, T::value> *p) { return 42; }
int main() { return f(0, nullptr); } // cf-fail

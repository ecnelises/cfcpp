/* cf-test
purpose = "Report ambiguity when deduction encounters a non-deduced size expression."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, int N = sizeof(T)> struct Box {};
template<class T, int N> int pick(Box<T, N>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); } // cf-fail

/* cf-test
purpose = "Preserve incomparable patterns nested within an outer template-id."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> struct Wrap {};
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class V> int pick(Wrap<Box<T, T, V>>) { return 1; }
template<class T, class U> int pick(Wrap<Box<T, U>>) { return 42; }
int main() { return pick(Wrap<Box<int>>{}); } // cf-fail

/* cf-test
purpose = "Diagnose a tie between independent restrictions on the second and third arguments."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class V> int pick(Box<T, T, V>) { return 1; }
template<class T, class U> int pick(Box<T, U>) { return 42; }
int main() { return pick(Box<int>{}); } // cf-fail

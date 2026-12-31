/* cf-test
purpose = "Keep pointers to different parameters distinct even when the call substitutes equal types."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class U> int pick(Box<T, U, T *>) { return 1; }
template<class T, class U> int pick(Box<T, U>) { return 42; }
int main() { return pick(Box<int>{}); } // cf-fail

/* cf-test
purpose = "Reject an incorrect fixed member type inside a template argument."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {};
template<class> struct Tag {};
template<class T> int get(Tag<int Box<T>::*>) { return 42; }
int main() { return get(Tag<long Box<long>::*>{}); } // cf-fail

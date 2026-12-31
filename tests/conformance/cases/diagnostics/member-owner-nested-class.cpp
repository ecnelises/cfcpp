/* cf-test
purpose = "Reject an incorrect fixed class inside a template argument."
clauses = ["temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct Box {};
template<class> struct Tag {};
template<class T> int get(Tag<T Box<int>::*>) { return 42; }
int main() { return get(Tag<int Box<char>::*>{}); } // cf-fail

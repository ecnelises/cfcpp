/* cf-test
purpose = "A fixed template-id does not name a primary in a template friend declaration."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.friend.type"
*/
template<class> struct R {};
template<class T> struct X {
  template<class U> friend class R<int>; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }

/* cf-test
purpose = "A friend template cannot form a specialization from its enclosing template parameter."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.friend.type"
*/
template<class> struct R {};
template<class T> struct X {
  template<class U> friend class R<T *>; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }

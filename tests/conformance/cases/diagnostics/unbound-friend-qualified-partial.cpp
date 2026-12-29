/* cf-test
purpose = "A global qualifier does not permit a partial specialization in a friend grant."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.friend.type"
*/
template<class> struct R {};
template<class T> struct X {
  template<class U> friend class ::R<U *>; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 0; }

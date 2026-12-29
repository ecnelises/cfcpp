/* cf-test
purpose = "A first declaration of a friend class template cannot supply a default type."
clauses = ["temp.param", "temp.friend", "temp.over.link"]
mode = "diagnose"
code = "E.friend.type"
*/
template<class T> struct X {
  template<class U = int> friend struct Y; // cf-fail
};
int main() { return sizeof(X<int>) ? 42 : 1; }

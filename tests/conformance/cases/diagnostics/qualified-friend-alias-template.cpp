/* cf-test
purpose = "A class template friendship cannot name an alias template."
clauses = ["temp.friend", "class.friend", "basic.lookup.qual"]
mode = "diagnose"
code = "E.friend.type"
*/
struct R {};
template<class T> using Reader = R;
template<class T> struct Box {
  template<class> friend class ::Reader; // cf-fail
};
int main() { return sizeof(Box<int>) ? 42 : 1; }

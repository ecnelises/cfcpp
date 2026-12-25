/* cf-test
purpose = "Require a qualified friend class template to exist"
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.friend.type"
*/
namespace n {}
struct Box {
  template<class T> friend struct n::Missing; // cf-fail
};

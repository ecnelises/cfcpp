/* cf-test
purpose = "A qualified friend does not grant access to a different primary with the same unqualified name"
clauses = ["temp.friend", "class.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
namespace good { template<class T> struct Read; }
struct Box {
private:
  int value = 42;
  template<class T> friend struct good::Read;
};
namespace bad {
template<class T> struct Read {
  int get(T &b) { return b.value; } // cf-fail
};
}
int main() {
  Box b;
  return bad::Read<Box>{}.get(b);
}

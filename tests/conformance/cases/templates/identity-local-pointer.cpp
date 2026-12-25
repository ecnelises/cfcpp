/* cf-test
purpose = "Neither an ordinary overload nor a template specialized with a pointer to a local type aliases the other translation unit."
clauses = ["basic.link", "temp.type", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-local-pointer.cc"]
*/
namespace { struct Tag {}; }
template<class T> int stamp() { static int n = 0; return ++n; }
int get(Tag*) { return 20; }
int own() { return get(nullptr) + stamp<Tag*>(); }
int peer();
int main() {
  int first = own();
  return first + peer();
}

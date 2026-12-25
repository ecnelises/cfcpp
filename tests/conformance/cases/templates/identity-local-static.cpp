/* cf-test
purpose = "A static local, inline variable, and class data member follow the type argument's translation unit."
clauses = ["basic.link", "temp.type", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-local-static.cc"]
*/
namespace { enum Tag { tag }; }
template<class T> int serial() { static int n = 0; return ++n; }
template<class T> inline int count = 0;
template<class T> struct Instance { inline static int n = 0; };
template<class T> int tick() {
  return serial<T>() + ++count<T> + ++Instance<T>::n;
}
int own() { return 10 * tick<Tag>() + tick<int>(); }
int peer();
int main() {
  int first = own();
  return first + peer();
}

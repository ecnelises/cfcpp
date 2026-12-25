/* cf-test
purpose = "An out-of-class definition follows the owner specialization across data and function definitions."
clauses = ["basic.link", "temp.type", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-local-out-of-class.cc"]
*/
namespace { struct Tag {}; }
template<class T> struct Box { static int n; static int tick(); };
template<class T> int Box<T>::n = 20;
template<class T> int Box<T>::tick() { return ++n; }
int own() { return Box<Tag>::tick(); }
int peer();
int main() {
  int first = own();
  return first + peer();
}

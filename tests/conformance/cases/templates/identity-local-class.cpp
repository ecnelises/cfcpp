/* cf-test
purpose = "Member calls keep the stride of the local argument type even through a nested class specialization."
clauses = ["basic.link", "temp.type", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-local-class.cc"]
*/
template<class T> struct Pair {
  T elements[2];
  T &second() { return elements[1]; }
};
template<class T> struct Box { T part; };
namespace { struct Part { int value; }; }
int own() {
  Pair<Box<Part>> p{};
  p.elements[1].part.value = 12;
  return p.second().part.value;
}
int peer();
int main() {
  int first = own();
  return first + peer();
}

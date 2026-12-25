template<class T> struct Pair {
  T elements[2];
  T &second() { return elements[1]; }
};
template<class T> struct Box { T part; };
namespace { struct Part { int pad[2]; int value; }; }
int peer() {
  Pair<Box<Part>> p{};
  p.elements[1].part.value = 30;
  return p.second().part.value;
}

/* cf-test
purpose = "Call in both directions across a linkage specification while retaining a module-local overload."
clauses = ["module.unit", "dcl.link", "basic.link"]
units = ["units/global_link_bridge.cppm"]
mode = "run"
result = 42
*/
namespace bridge {
enum class Flag { add = 2 };
struct Packet {
  int first, second;
  int total() const;
};
struct Family {
  struct Token {
    int value;
  };
  static int base;
};
template<class T> struct Box {
  T value;
};
int callback(const Packet *, Family::Token);
int combine(Packet, Box<int>, Flag);
int dispatch(int);
} // namespace bridge
namespace bridge {
int callback(const Packet *p, Family::Token token) {
  return p->total() + token.value + Family::base;
}
} // namespace bridge
int main() {
  if (bridge::Family::base != 1 || bridge::Packet{11, 21}.total() != 32)
    return 1;
  return bridge::dispatch(bridge::combine({11, 21}, {6}, bridge::Flag::add));
}

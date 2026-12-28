export module global_link_bridge;
extern "C++" {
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
int Family::base = 1;
int Packet::total() const { return first + second; }
int combine(Packet p, Box<int> b, Flag f) {
  return callback(&p, {b.value}) + int(f);
}
} // namespace bridge
}
namespace bridge {
int dispatch(long n) { return int(n) + 1; }
} // namespace bridge
extern "C++" {
namespace bridge {
int dispatch(int n) { return dispatch(long(n)); }
} // namespace bridge
}

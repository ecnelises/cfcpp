struct Tag {};
constexpr int tag(Tag) { return 1; }
template<class T> struct Cell {
  int n = 0;
  void operator=(Cell&&) requires (tag(T{}) == 1) { n = 1; }
  void operator=(const Cell&&) requires (tag(T{}) == 2) { n = 2; }
};
struct Box { Cell<Tag> c[2]; };
void one(Box& a, Box& b) { a = static_cast<Box&&>(b); }

struct Tag {};
constexpr int tag(Tag) { return 1; }
template<class T> struct Cell {
  int n = 0;
  Cell(const Cell&) requires (tag(T{}) == 1) {}
  Cell(const volatile Cell&) requires (tag(T{}) == 2) {}
};
struct Box { Cell<Tag> c; Box(const Box&) = default; };
void one(Box& a, Box& b) { Box x(b); }

struct Tag {};
constexpr int tag(Tag) { return 1; }
template<class T> struct Cell {
  Cell() = default;
  Cell(const Cell&) requires (tag(T{}) == 1) {}
  Cell(const volatile Cell&) requires (tag(T{}) == 2) {}
};
struct Inner { Cell<Tag> leaf; };
struct Box { Inner value; };
void one(Box& arg) { Box local = arg; }

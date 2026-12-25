struct Tag {};
constexpr int tag(Tag) { return 1; }
template<class T> struct Cell {
  Cell() = default;
  Cell(Cell&&) requires (tag(T{}) == 1) {}
  Cell(const Cell&) {}
};
struct Box { Cell<Tag> data; };
void consume(Box);
void use1(Box& arg) { consume(static_cast<Box&&>(arg)); }

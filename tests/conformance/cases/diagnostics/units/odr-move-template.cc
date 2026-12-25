struct Tag {};
constexpr int tag(Tag) { return 1; }
template<class T> struct Cell {
  Cell() = default;
  Cell(Cell&&) requires (tag(T{}) == 1) {}
  Cell(const Cell&) {}
};
template<class T> struct Row { Cell<T> data; };
using Box = Row<Tag>;
void one(Box& arg) { Box local = static_cast<Box&&>(arg); }

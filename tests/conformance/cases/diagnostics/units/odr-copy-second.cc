struct Tag {};
constexpr int tag(Tag) { return 1; }
template<class T> struct Cell {
  Cell() = default;
  Cell(const Cell&) requires (tag(T{}) == 1) {}
  Cell(const volatile Cell&) requires (tag(T{}) == 2) {}
};
struct First { First() = default; First(const First&) {} };
struct Box { First fixed; Cell<Tag> differing; };
void one(Box& arg) { Box local = arg; }

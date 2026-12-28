export module global_link_method;
extern "C++" {
namespace wire {
struct Cell {
  int v;
  int add(int) const;
};
int Cell::add(int x) const { return v + x; }
} // namespace wire
}

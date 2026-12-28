export module global_link_pointer;
extern "C++" {
namespace wire {
struct Cell {
  int value;
};
int find(const Cell *c) { return c->value; }
} // namespace wire
}

export module global_link_static;
extern "C++" {
namespace wire {
struct Store {
  static int x;
};
int Store::x = 42;
} // namespace wire
}

export module global_link_templ;
extern "C++" {
namespace wire {
template<class T> struct Box {
  T x;
};
int value(Box<int> p) { return p.x; }
} // namespace wire
}

export module global_link_special;
extern "C++" {
namespace wire {
template<class T> int twice(T x) { return x * 2; }
template int twice<int>(int);
} // namespace wire
}

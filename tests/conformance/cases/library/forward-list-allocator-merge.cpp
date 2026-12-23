/* cf-test
purpose = "Transfer nodes without constructing new values during merge."
clauses = ["forward.list.ops"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.ops"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
struct Log {
  void *pointers[64]{};
  int owners[64]{};
  int live = 0;
  int made = 0;
  int lost = 0;
  int budget = -1;
  bool error = false;
  void track(void *p, int owner) {
    for (int i = 0; i < 64; ++i)
      if (!pointers[i]) {
        pointers[i] = p;
        owners[i] = owner;
        ++live;
        return;
      }
    error = true;
  }
  void untrack(void *p, int owner) {
    for (int i = 0; i < 64; ++i)
      if (pointers[i] == p) {
        if (owners[i] != owner)
          error = true;
        pointers[i] = nullptr;
        --live;
        return;
      }
    error = true;
  }
  bool ok() const { return !live && !error && made == lost; }
};
template <class T> struct A {
  using value_type = T;
  Log *log;
  int id;
  A(Log &l, int i) noexcept : log(&l), id(i) {}
  template <class U> A(const A<U> &a) noexcept : log(a.log), id(a.id) {}
  A select_on_container_copy_construction() const { return A(*log, id + 1); }
  template <class U> bool operator==(const A<U> &a) const noexcept {
    return id == a.id && log == a.log;
  }
  T *allocate(std::size_t n) {
    if (log->budget == 0)
      throw std::bad_alloc();
    if (log->budget > 0)
      --log->budget;
    auto p = std::allocator<T>{}.allocate(n);
    log->track(p, id);
    return p;
  }
  void deallocate(T *p, std::size_t n) noexcept {
    log->untrack(p, id);
    std::allocator<T>{}.deallocate(p, n);
  }
  template <class U, class... Args> void construct(U *p, Args &&...args) {
    std::construct_at(p, std::forward<Args>(args)...);
    if constexpr (std::is_same_v<U, int>)
      ++log->made;
  }
  template <class U> void destroy(U *p) noexcept {
    if constexpr (std::is_same_v<U, int>)
      ++log->lost;
    std::destroy_at(p);
  }
};
using V = std::forward_list<int, A<int>>;
int main() {
  Log log;
  int n = 0;
  {
    V a({1, 20}, A<int>(log, 3));
    V b({21}, A<int>(log, 3));
    int old = log.made;
    a.merge(b);
    if (old != log.made || !b.empty())
      return 1;
    for (int x : a)
      n += x;
  }
  return log.ok() ? n : 2;
}

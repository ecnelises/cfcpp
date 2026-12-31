export module semantic_construct_target;

export namespace Source {
using Count = int;
struct Item { int n; };
template<class T> struct Box {
  T n = 42;
  constexpr T get() const { return n; }
};
template<class T> using Storage = Box<T>;
}

export namespace Read {
namespace Source { using Count = bool; }
template<class T> constexpr int count(T x) {
  return ::Source::Count(x) + static_cast<::Source::Count>(x);
}
template<class T> constexpr int item(T x) {
  return ::Source::Item{x}.n;
}
template<class T> constexpr int empty() { return ::Source::Box<T>{}.get(); }
template<class T> constexpr int value(T x) {
  return ::Source::Storage<T>{x}.n;
}
template<class T> constexpr int paren(T x) {
  return ::Source::Box<T>(x).get();
}
}

export module semantic_block_types;

namespace Model {
template<class T> struct Box {
  T value = 42;
  constexpr T read() const { return value; }
};
template<class T> using Storage = Box<T>;
}
export namespace Consumer {
template<class T> constexpr int unpack(T x) {
  using Slot = ::Model::Storage<T>;
  using Local = Slot;
  Local copy{x};
  return copy.read() + 2;
}
template<class T> constexpr int fresh() {
  ::Model::Box<T> local;
  return local.value;
}
template<class T> constexpr int unnamed(T x) {
  using Item = ::Model::Box<T>;
  return Item{x}.value;
}
}

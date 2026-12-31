export module semantic_block_init;

export template<class T, class... Args> constexpr int construct(Args... args) {
  T item(args...);
  return item.value;
}
export template<class T, class... Args> constexpr T scalar(Args... args) {
  T item(args...);
  return item;
}
export template<class T> constexpr int assign(T input) {
  T item;
  item = input;
  return item;
}

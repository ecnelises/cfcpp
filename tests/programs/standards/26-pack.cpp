template <class... Ts> constexpr int last(Ts... values) {
  return values...[sizeof...(values) - 1];
}
int main() {
  static_assert(last(6, 7, 42) == 42);
  return last(4, 42);
}

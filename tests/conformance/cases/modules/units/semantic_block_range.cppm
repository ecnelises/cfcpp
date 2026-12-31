export module semantic_block_range;

export template<class T> struct Item { T n; };
export template<class Range> constexpr int accumulate(Range &values) {
  using Element = Item<int>;
  int sum = 0;
  for (Element e : values) sum += e.n;
  return sum;
}
export template<class T> constexpr int advance(T x) {
  int count = 0;
  for (Item<T> i(x); i.n < 42; ++i.n) ++count;
  return count;
}

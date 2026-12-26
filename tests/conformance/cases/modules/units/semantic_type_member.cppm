export module semantic_type_member;

export template <class T> concept PositiveTag = T::size > 0;

export template <class T> inline constexpr int doubled_value = T::value * 2;

export template <class T>
  requires(T::size > 0)
struct SizedBuf {
  static_assert(T::size <= 16);
  int data[T::size];
  constexpr int total() const { return T::value + T::size; }
};

export template <class T> constexpr int extract_sum() {
  return T::value + T::tag;
}

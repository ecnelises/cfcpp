export module semantic_sizeof;

export template <class T>
concept FitsInLongLong = sizeof(T) <= sizeof(unsigned long long);

export template <class T>
inline constexpr unsigned long type_ratio = sizeof(T) / alignof(double) >= 0
                                                ? sizeof(int) + alignof(double)
                                                : 0;

export template <class T> constexpr int query_sizes(T x) {
  return int(sizeof(x) + sizeof x + sizeof(int) + alignof(double));
}

export template <class T> constexpr int expr_sizes(T a, T b) {
  return int(sizeof(a + b) + sizeof(T));
}

export template <class T> constexpr int ptr_sizes(const T *p) {
  return int(sizeof(*p) + sizeof *p);
}

export template <class T> struct SizedBuf {
  T data[4] = {};
  constexpr int total_bytes() const { return int(sizeof(this->data)); }
  constexpr int elem_bytes() const { return int(sizeof(this->data[0])); }
};

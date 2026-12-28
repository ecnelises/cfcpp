export module semantic_bound_address;
export template<class T, T *V> struct Tag {
  static constexpr bool ok = V == nullptr;
};
export using A = Tag<int, nullptr>;

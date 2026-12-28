export module semantic_bound_dependent;
export template<class T, class U, typename T::type K, U V = 2> struct Total {
  static constexpr int value = V + K;
};

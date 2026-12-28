export module semantic_bound_width;
export constexpr unsigned stride = 2;
export template<decltype(stride) N = 21> struct Count {
  char bytes[N * 2];
};

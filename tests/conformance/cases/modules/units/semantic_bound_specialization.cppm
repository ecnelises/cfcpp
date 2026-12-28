export module semantic_bound_specialization;
export template<class T, T N> struct Tag {
  T n;
};
template<> struct Tag<int, 2> {
  int value;
};

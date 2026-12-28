export module semantic_memberid_nested;
template<class T> struct Tag {
  char n;
};
export template<class T, class U> constexpr int eval(T &x, U) {
  return x.template get<Tag<U>>();
}

export module semantic_selected_member;
template<class T> int plus(T n) { return n + 2; }
export struct Data {
  int n;
  inline int get() const { return plus(n); }
};

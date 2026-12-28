export module semantic_selected_const_ref;
template<class T> int add(const T &n) { return int(n) + 2; }
export inline int call(int n) { return add(n); }

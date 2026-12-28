export module semantic_selected_later_definition;
template<class T> int add(T n);
export inline int run(int n) { return add(n); }
template<class T> int add(T n) { return n + 1; }

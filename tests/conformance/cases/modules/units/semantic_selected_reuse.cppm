export module semantic_selected_reuse;
export template<class T> int amount(T n) { return int(n) + 2; }
export inline int call(int n) { return amount(n); }

export module semantic_selected_same;
template<class T> int calc(T n) { return int(n) + 1; }
export inline int calc(int n) { return calc<int>(n); }

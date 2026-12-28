export module semantic_selected_explicit;
template<class T> int amount(int n) { return n + int(sizeof(T)); }
export inline int call() { return amount<long long>(34); }

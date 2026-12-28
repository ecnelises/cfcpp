export module semantic_selected_negative;
template<int N> int plus(int n) { return n + N; }
export inline int call() { return plus<-2>(44); }

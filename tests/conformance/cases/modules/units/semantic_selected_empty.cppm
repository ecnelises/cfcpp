export module semantic_selected_empty;
template<class... T> int size() { return 42 - sizeof...(T); }
export inline int call() { return size<>(); }

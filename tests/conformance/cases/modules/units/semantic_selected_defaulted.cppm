export module semantic_selected_defaulted;
template<class T = int> int measure() { return int(sizeof(T)); }
export inline int call() { return measure<>() + 38; }

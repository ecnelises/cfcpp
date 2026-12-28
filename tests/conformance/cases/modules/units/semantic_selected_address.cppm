export module semantic_selected_address;
template<class T> int sz() { return sizeof(T); }
export inline int pick() { return sz<int (*)(int)>() + 34; }

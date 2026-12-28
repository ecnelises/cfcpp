export module semantic_selected_pack;
template<class... T> int add(T... n) { return (n + ... + 0); }
export inline int call(int n) { return add(n, 20, 2); }

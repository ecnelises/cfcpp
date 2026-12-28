export module semantic_instantiated_private;
export template<class T> T add(T n) { return n + n; }
int use() { return add(9); }

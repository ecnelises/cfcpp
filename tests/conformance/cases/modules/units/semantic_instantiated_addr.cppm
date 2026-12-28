export module semantic_instantiated_addr;
export template<class T> T add(T n) { return n + n; }
template int add(int);
export auto pick() -> int (*)(int) { return &add<int>; }

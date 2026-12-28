export module semantic_lookup_late_function;
template<class U> int pick(U) { return 42; }
export template<class T> int run(T x) { return pick(x); }
inline int pick(int) { return 1; }

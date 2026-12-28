export module semantic_lookup_late_template;
inline int pick(long) { return 42; }
export template<class T> int run(T x) { return pick(x); }
template<class U> int pick(U) { return 2; }

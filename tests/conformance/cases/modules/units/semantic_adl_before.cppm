export module semantic_adl_before;

export template<class T> int run(T x) { return pick(x); }
template<class U> int pick(U) { return 0; }

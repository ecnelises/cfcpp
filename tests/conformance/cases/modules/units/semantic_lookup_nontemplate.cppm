export module semantic_lookup_nontemplate;
template<class T> int pick(T) { return 0; }
export template<class T> int run(T x) { return pick(x); }

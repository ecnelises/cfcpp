export module semantic_kind_match_single;
export template<int N, class T> int eval(T &x) { return x.template run<N>(); }

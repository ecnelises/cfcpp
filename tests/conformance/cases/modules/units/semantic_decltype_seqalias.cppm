export module semantic_decltype_seqalias;
export template<class... Ts> struct Seq {};
export template<class V> using Ptr = V *;
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<Seq<Ptr<decltype(u)>>...>();
}
